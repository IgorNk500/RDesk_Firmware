// reticulum_backend/interfaces/LoRaInterface.h
// Reticulum Bridge mode backend interface (LoRa)
// Made for C++
// Copyright 2026 IgorNk500
#pragma once
#include <cstddef>
#include <cstdint>
//#include <math.h>
#include <FreeRTOS.h>

#include "reticulum_backend/logging.h"
#include "reticulum_backend/defs.h"

#include <microReticulum/Interface.h>
#include <microReticulum/Bytes.h>
//#include <microReticulum/Type.h>

#include <lora_defaults.h>
#include "radio.hpp"
#include "ui/console/BaseConsole.hpp"

#ifndef RBRIDGE_LORA_INTERFACE_NAME
#define RBRIDGE_LORA_INTERFACE_NAME "LoRaInterface"
#endif

namespace LoRaInterface {
    static StreamBufferHandle_t _rxStream = nullptr;

class LoRaInterface : public RNS::InterfaceImpl {
private:
    ReticulumBridge::BaseConsole *console = nullptr;

#pragma region Interrput handler
    //volatile bool _input_handler_enabled = true;
    //volatile bool _input_data_ready      = false;

    //volatile bool _output_handler_enabled = false;
    //volatile bool _output_data_sent       = false;
    volatile bool _handler_flag = false;

    // Instance elevator
    static LoRaInterface*& instance() { static LoRaInterface* p = nullptr; return p; }

    // Input & Output handler
    static void IRAM_ATTR _handler() {
        LoRaInterface* e = instance();
        if (!e) return;

        e->_handler_flag = true;
    }

#pragma endregion

    // Frame processor variables
    uint8_t _frame_rx_seq = RETICULUM_SEQ_UNSET;
    uint8_t _frame_buffer[508]; // Assemble buffer. 254 * 2 for split frames (see processIncomingFrame())
    size_t  _frame_buffer_len = 0;

    // Split frames sender second frame buffer
    uint8_t _txsplit_buffer[255];
    size_t _txsplit_buffer_len = 0;

    // Split frames flag
    bool _split = false;

public:
    // Interface bitrate
    // _bitrate = spreading_factor * ( (4.0 / coding_rate) / (pow(2, spreading_factor) / (bandwidth_khz)) ) * 1000.0;
    static constexpr uint32_t BITRATE_GUESS = static_cast<uint32_t>(
    //    CONFIG_LORA_SF * ( (4.0 / CONFIG_LORA_CR) / ((1ULL << CONFIG_LORA_SF) / (CONFIG_LORA_BW)) ) * 1000.0 + 0.5 // 0.5: 3124 -> 3125
          (CONFIG_LORA_SF * 4.0 * CONFIG_LORA_BW * 1000.0) / (CONFIG_LORA_CR * (1ULL << CONFIG_LORA_SF)) // Optimized formula
    ); // bps

    static constexpr uint32_t HW_MTU = 508; // 508 - max

    LoRaInterface(ReticulumBridge::BaseConsole new_console, const char* name = RBRIDGE_LORA_INTERFACE_NAME) : 
    InterfaceImpl(name), console(&new_console) {
        // Interface configuration
        _IN = true;
        _OUT = true;
        _HW_MTU = HW_MTU;
        _bitrate = BITRATE_GUESS;
    }

    /// @brief Initialize interface
    /// @returns Status: `true` - completed; `false` - Cannot begin or set frequency
    bool start() override {
        console->println("LoRa: INFO: Preparing buffer");
        _rxStream = xStreamBufferCreate(CONFIG_BLORA_BUFFER_SIZE, 1);

        console->println("LoRa: INFO: Starting LoRa");
        
        // Startup radio
        short status = RDesk_Radio::begin();

        if (status != RDesk_Radio::success) return false;

        // Set region (zone) frequency
        status = RDesk_Radio::radio.setFrequency(RETICULUM_FREQUENCY);

        if (status != RDesk_Radio::success) return false;

        // Set interrputs
        instance() = this;
        RDesk_Radio::radio.setDio1Action(this->_handler);

        // Start receiving
        status = RDesk_Radio::radio.startReceive();

        return status == RDesk_Radio::success;
    }

    // Deinit interface
    void stop() override {
        // Remove interrputs
        RDesk_Radio::radio.clearPacketReceivedAction();
        RDesk_Radio::radio.clearPacketSentAction();

        // Shutdown, BUT NOT DEINIT
        RDesk_Radio::sleep();

        // Reset variables
        _handler_flag = false;

        // Reset packet assembler variables
        _frame_rx_seq = RETICULUM_SEQ_UNSET;
        _frame_buffer_len = 0;

        // Dealloc queue buffer
        delete _rxStream;
        _rxStream = nullptr;

        // Remove pointer to console
        console = nullptr;
    }

    // Update interface
    void loop() override {
        if (_handler_flag) {
            _handler_flag = false;

            uint32_t irq = RDesk_Radio::radio.getIrqFlags();


            // Incoming
            if (irq & RADIOLIB_SX126X_IRQ_RX_DONE) {
                size_t len = RDesk_Radio::radio.getPacketLength();
                if (len == 0 || len > RADIOLIB_SX126X_MAX_PACKET_LENGTH) return;

                #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
                console->printf("LoRa: DEBUG: RX: len=%d\n", len);
                #endif

                uint8_t buf[RADIOLIB_SX126X_MAX_PACKET_LENGTH];

                if (RDesk_Radio::radio.readData(buf, len) == RDesk_Radio::success) {
                    processIncomingFrame(buf, len);
                }
            }

            // Outcoming            
            if ((irq & RADIOLIB_SX126X_IRQ_TX_DONE) && _split) { // If first frame sent...
                // ...Send second frame
                #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
                console->printf("LoRa: DEBUG: TX SECOND: len=%d\n", _txsplit_buffer_len);
                #endif

                _split = false;
                short status = RDesk_Radio::radio.startTransmit(_txsplit_buffer, _txsplit_buffer_len);
                if (status != RDesk_Radio::success) {
                    console->printf("LoRa: ERROR: Cannot TX second for split. Error: %i\n", status);
                }

            }

            RDesk_Radio::radio.clearIrqFlags(irq);
        }
    }

    // Frame processor
    void processIncomingFrame(const uint8_t* frame, size_t frame_len) {
        if (frame_len < 2) return; // min: 2

        const uint8_t header = frame[0];                             // frame header
        const uint8_t seq    = header & RETICULUM_SEQ_MASK;          // seq
        const bool    split  = (header & RETICULUM_FLAG_SPLIT) != 0; // is packet splitted

        // Data (payload)
        const uint8_t* payload = frame + 1;
        const size_t payload_len = frame_len - 1;

        if (!split) {
            // Single frame
            if (_frame_rx_seq != RETICULUM_SEQ_UNSET) {
                _frame_rx_seq = RETICULUM_SEQ_UNSET;
                _frame_buffer_len = 0;
            }
            RNS::Bytes data(payload, payload_len);
            handle_incoming(data);
            return;
        }

        // Split frames
        if (_frame_rx_seq == RETICULUM_SEQ_UNSET || _frame_rx_seq != seq) {
            // First frame
            _frame_rx_seq = seq;
            _frame_buffer_len = 0;
            if (payload_len > sizeof(_frame_buffer)) return;
            memcpy(_frame_buffer, payload, payload_len);
            _frame_buffer_len = payload_len;
            return;
        }

        if (_frame_buffer_len + payload_len > sizeof(_frame_buffer)) {
            // Second frame
            _frame_rx_seq = RETICULUM_SEQ_UNSET;
            _frame_buffer_len = 0;
            return;
        }

        // Assemble frame (s) to packet
        memcpy(_frame_buffer + _frame_buffer_len, payload, payload_len);
        _frame_buffer_len += payload_len;

        // Send to Reticulum
        RNS::Bytes data(_frame_buffer, _frame_buffer_len);
        handle_incoming(data);

        _frame_rx_seq = RETICULUM_SEQ_UNSET;
        _frame_buffer_len = 0;
    }

    // Get interface name
    constexpr std::string toString() const override {
        return "LoRaInterface[" + _name + "]";
    }
protected:
    bool send_outgoing(const RNS::Bytes& data) override {
        if (data.size() > 508) return false;

        const uint8_t seqNibble = static_cast<uint8_t>(RNS::Cryptography::randomnum(256)) & 0xF0;

        /*
        #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
        console->printf("LoRa: DEBUG: TX: size=%d, mode=%s\n", data.size(),
                        (data.size() <= 254) ? "single" : "split");
        #endif
        */

        if (data.size() <= 254) {
            // Single frame
            uint8_t buffer[255];
            buffer[0] = seqNibble;
            memcpy(buffer + 1, data.data(), data.size());

            short status = RDesk_Radio::radio.startTransmit(buffer, data.size() + 1);
            if (status == RDesk_Radio::success) {
                handle_outgoing(data);
                return true;
            } else {
                console->printf("LoRa: ERROR: Cannot TX single. Error: %i\n", status);
                return false;
            }
        }

        // Split frames
        /// First
        const uint8_t header = seqNibble | RETICULUM_FLAG_SPLIT;
        uint8_t buffer[255];
        buffer[0] = header;
        memcpy(buffer + 1, data.data(), 254);

        /// Second
        _txsplit_buffer[0] = header;
        const size_t second_size = data.size() - 254;
        memcpy(_txsplit_buffer + 1, data.data() + 254, second_size);
        _txsplit_buffer_len = second_size + 1;
        _split = true;

        /// Send first frame
        short status = RDesk_Radio::radio.startTransmit(buffer, 255);
        if (status == RDesk_Radio::success) {
            //this->_input_handler_enabled = true;
            return true;
        } else {
            console->printf("LoRa: ERROR: Cannot TX first for split. Error: %i\n", status);
            _split = false;
            return false;
        }
    }
};

} // namespace LoRaInterface
