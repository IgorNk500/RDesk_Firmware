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
    volatile bool _handler_enabled = true;
    volatile bool _data_ready      = false;

    // Instance elevator
    static LoRaInterface*& instance() { static LoRaInterface* p = nullptr; return p; }

    // Handler
    static void IRAM_ATTR _handler() {
        LoRaInterface* e = instance();
        if (!e) return;

        if (!e->_handler_enabled) return;
        e->_data_ready = true;
    }

#pragma endregion

    // Frame processor variables
    uint8_t _frame_rx_seq = RETICULUM_SEQ_UNSET;
    uint8_t _frame_buffer[508]; // Assemble buffer. 254 * 2 for split frames (see processIncomingFrame())
    size_t  _frame_buffer_len = 0;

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

        // Set interrput
        instance() = this;
        RDesk_Radio::radio.setPacketReceivedAction(this->_handler);

        // Start receiving
        status = RDesk_Radio::radio.startReceive();

        return status == RDesk_Radio::success;
    }

    // Deinit interface
    void stop() override {
        // Remove interrput
        RDesk_Radio::radio.clearPacketReceivedAction();

        // Shutdown, BUT NOT DEINIT
        RDesk_Radio::sleep();

        // Reset variables
        _handler_enabled = true;
        _data_ready = false;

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
        if (_data_ready) {
            _data_ready = false;

            size_t len = RDesk_Radio::radio.getPacketLength();
            if (len == 0 || len > CONFIG_LORA_DATA_MAX_LEN) return;

            uint8_t buf[CONFIG_LORA_DATA_MAX_LEN];

            if (RDesk_Radio::radio.readData(buf, len) == RDesk_Radio::success) {

            }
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
        this->_handler_enabled = false;

        if (RDesk_Radio::radio.startTransmit(data.data(), data.size()) == RDesk_Radio::success) {
            handle_outgoing(data);
            this->_handler_enabled = true;
            return true;
        } else {
            this->_handler_enabled = true;
            return false;
        }
    }
};

} // namespace LoRaInterface