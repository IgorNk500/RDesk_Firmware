// reticulum_backend/interfaces/BluetoothInterface.h
// Reticulum Bridge mode backend interface (Bluetooth)
// Made for C++
// Copyright 2026 IgorNk500
#pragma once
#include <cstdint>
#include <FreeRTOS.h>

#include "reticulum_backend/logging.h"

#include <microReticulum/Interface.h>
#include <microReticulum/Bytes.h>
//#include <microReticulum/Type.h>
//using namespace RNS;

#include <NimBLEDevice.h>

#include <config.h>
#include <rnode/nus.h> // NUS from RNode used
#include "ui/console/BaseConsole.hpp"
//using ReticulumBridge::BaseConsole;

#include <reticulum_backend/defs.h>

#ifndef RBRIDGE_BLUETOOTH_INTERFACE_NAME
#define RBRIDGE_BLUETOOTH_INTERFACE_NAME "BluetoothInterface"
#endif

namespace BluetoothInterface {
    static StreamBufferHandle_t _rxStream = nullptr;

#pragma region BLE Callbacks
// BLE callbacks classes

// BLE callback handler
class BridgeCallbacks : public NimBLEServerCallbacks {
public:
    bool deviceConnected = false;
    ReticulumBridge::BaseConsole *console = nullptr;

    BridgeCallbacks(ReticulumBridge::BaseConsole *new_console) : NimBLEServerCallbacks(), console(new_console) {}

    void onConnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo) override {
        deviceConnected = true;
        console->println("Bluetooth: INFO: Client connected");
    }

    void onDisconnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo, int reason) override {
        deviceConnected = false;
        console->println("Bluetooth: INFO: Client disconnected");

        // Restart advertising
        NimBLEDevice::startAdvertising();
    }
};

// Characteristic callback handler
class BridgeRxCallbacks : public NimBLECharacteristicCallbacks {
private:
    SemaphoreHandle_t _sem = nullptr;

public:
    BridgeRxCallbacks(SemaphoreHandle_t new_sem) : NimBLECharacteristicCallbacks(), _sem(new_sem) {}

    // Data read handler
    void onWrite(NimBLECharacteristic* pCharacteristic, NimBLEConnInfo& connInfo) override {
        NimBLEAttValue value = pCharacteristic->getValue();
        const uint8_t* data = (const uint8_t*)value.data();
        size_t len = value.length();

        uint8_t prefix[2] = { uint8_t(len >> 8), uint8_t(len & 0xFF) };

        // Save data to the buffer
        xStreamBufferSend(_rxStream, prefix, 2, 0);
        xStreamBufferSend(_rxStream, data, len, 0);
    }

    void onStatus(NimBLECharacteristic* pCharacteristic, int code) override {
        // Notify success
        if (code == 0) {
            xSemaphoreGive(_sem);
        }
    }
};

#pragma endregion

class BluetoothInterface : public RNS::InterfaceImpl {
private:
    NimBLEServer *bleServer = nullptr;
    NimBLECharacteristic *bleCharacteristic = nullptr;

    const char *ble_name;
    ReticulumBridge::BaseConsole *console = nullptr;

    BridgeCallbacks callbacks;
    BridgeRxCallbacks rxCallbacks;

    // Package builder
    uint8_t _package_buffer[CONFIG_BLU_BUFFER_CAP];
    size_t  _package_buffer_len = 0;
    uint8_t _package_buffer_expectedSeq = 0;

    // Semaphore
    SemaphoreHandle_t _tx_sem = nullptr;

public:
    // Interface bitrate
    static constexpr uint32_t BITRATE_GUESS = 700000; // bps
    static constexpr uint32_t HW_MTU        = 500;    // 508 - max

    bool deviceConnected;

    BluetoothInterface(ReticulumBridge::BaseConsole new_console, const char* new_ble_name = CONFIG_BLU_NAME, 
                       const char* name = RBRIDGE_BLUETOOTH_INTERFACE_NAME) : 
    InterfaceImpl(name), console(&new_console), deviceConnected(false), ble_name(new_ble_name),
    callbacks(&new_console), rxCallbacks(_tx_sem) {
        // Interface configuration
        _IN = true;
        _OUT = true;
        _HW_MTU = HW_MTU;
        _bitrate = BITRATE_GUESS;
    }

    /// @brief Initialize interface
    /// @returns `true`
    bool start() override {
        console->println("Bluetooth: INFO: Preparing buffer");
        _rxStream = xStreamBufferCreate(CONFIG_BLU_BUFFER_SIZE, 1);
        _tx_sem = xSemaphoreCreateBinary();

        console->println("Bluetooth: INFO: Starting bluetooth");
        NimBLEDevice::init(ble_name);

        console->println("Bluetooth: INFO: Configuring bluetooth");
        bleServer = NimBLEDevice::createServer();
        bleServer->setCallbacks(&this->callbacks); // Configure callbacks

        NimBLEService* bleService = bleServer->createService(NUS_SERVICE_UUID); // Configure service

        // TX - notify
        bleCharacteristic = bleService->createCharacteristic( // Configure characteristic
            NUS_TX_CHAR_UUID,
            NIMBLE_PROPERTY::NOTIFY
        );

        // RX - write / write without response
        NimBLECharacteristic* bleRxCharacteristic = bleService->createCharacteristic(
            NUS_RX_CHAR_UUID,
            NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR
        );
        bleRxCharacteristic->setCallbacks(&this->rxCallbacks);

        console->println("Bluetooth: INFO: Starting bluetooth service");
        bleService->start();

        console->println("Bluetooth: INFO: Configuring advertising");
        NimBLEAdvertising* bleAdvertising = NimBLEDevice::getAdvertising();
        bleAdvertising->addServiceUUID(NUS_SERVICE_UUID);
        bleAdvertising->setName(ble_name);

        console->println("Bluetooth: INFO: Starting advertising");
        bleAdvertising->start();

        console->println("Bluetooth: INFO: Interface bootstrap completed");

        return true;
    }

    // Deinit interface
    void stop() override {
        if (bleServer == nullptr) return;

        console->println("Bluetooth: INFO: Shutting down...");
        console->println("Bluetooth: Please, wait");

        // Stop advertising
        NimBLEDevice::stopAdvertising();

        // Disconnect devices
        //if (deviceConnected) {
        //  NimBLEDevice::disconnectAll();
        //}

        // Deinit and dealloc callbacks, servers, objects and etc.
        // NimBLEDevice::deinit(true) automatically disconnects devices
        if (!NimBLEDevice::deinit(true)) {
            console->println("Bluetooth: ERROR: Cannot shutdown fully");
            console->println('Bluetooth: TIP: Try reboot device (only via "Reboot" in main screen!!!)');
        }

        // Set to NULL pointer for security
        bleServer = nullptr;
        bleCharacteristic = nullptr;

        // Dealloc queue buffer
        delete _rxStream;
        _rxStream = nullptr;

        // Remove pointer to console
        console = nullptr;
    }

    // Update interface
    void loop() override {
        if (xStreamBufferIsEmpty(_rxStream) == pdFALSE) {
            // Unpack data

            /// Get prefix
            uint8_t prefix[2];
            if (xStreamBufferReceive(_rxStream, prefix, 2, 0) != 2) return; // Check prefix
            uint16_t len = (uint16_t(prefix[0]) << 8) | prefix[1];
            if (xStreamBufferBytesAvailable(_rxStream) < len) return;       // Check status

            /// Get frame
            uint8_t frame[CONFIG_BLU_FRAME_SIZE];
            xStreamBufferReceive(_rxStream, frame, len, 0);

            // Process frame
            processIncomingFrame(frame, len);
        }
    }

    // Frame processor
    void processIncomingFrame(const uint8_t* frame, size_t frame_len) {
        // SEQ | FLAGS | LENGTH (2 BE)
        if (frame_len < 4) return;

        const uint8_t  seq   = frame[0];
        const uint8_t  flags = frame[1];
        const uint16_t len   = (uint16_t(frame[2]) << 8) | frame[3];

        // Check frame len
        if (frame_len != 4u + len) return;

        if ((flags & RETICULUM_FLAG_KEEPALIVE) != 0) {
            _package_buffer_len = 0;
            return;
        }

        // Check health
        if (seq != _package_buffer_expectedSeq) {
            // Break the package
            _package_buffer_len = 0;
        }

        // IGNORE uint8_t overflow
        _package_buffer_expectedSeq = uint8_t(seq + 1);

        // Write payload
        if (len > 0) {
            memcpy(_package_buffer + _package_buffer_len, frame + 4, len);
            _package_buffer_len += len;
        }
        
        // Full package (packet) completion
        if ((flags & RETICULUM_FLAG_MORE) == 0) {
            RNS::Bytes packet(_package_buffer, _package_buffer_len);
            handle_incoming(packet); // Handle packet
            _package_buffer_len = 0; // Reset position
        }

        #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
        console->printf("Bluetooth: DEBUG: RX BLE: len=%d\n", frame_len);
        #endif
    }

    // Get interface name
    constexpr std::string toString() const override {
        return "BluetoothInterface[" + _name + "]";
    }

protected:
    bool send_outgoing(const RNS::Bytes& data) override {
        // Some checks
        if (bleServer == nullptr || bleCharacteristic == nullptr || _tx_sem == nullptr) return false;
        if (data.size() > 500) return false; // 500 - max for Bluetooth

        const uint16_t mtu = NimBLEDevice::getMTU();
        if (mtu <= 4) {
            console->print("Bluetooth: ERROR: Wrong device MTU: ");
            console->println(mtu);
            return false;
        }

        const size_t max_payload = static_cast<size_t>(mtu) - 4;

        // TX Fragmentation
        uint8_t tx_seq = 0;
        size_t offset = 0;
        while (offset < data.size()) {
            const size_t chunkLen =
                min(max_payload, data.size() - offset);
            const bool more = (offset + chunkLen) < data.size();

            // Make header
            // SEQ | FLAGS | LENGTH (2 BE)
            uint8_t frame[260];
            frame[0] = tx_seq;
            frame[1] = more ? RETICULUM_FLAG_MORE : 0x00;
            frame[2] = static_cast<uint8_t>((chunkLen >> 8) & 0xFF);
            frame[3] = static_cast<uint8_t>(chunkLen & 0xFF);
            memcpy(frame + 4, data.data() + offset, chunkLen);

            const size_t frame_len = 4 + chunkLen;

            // Send data
            bool sent = false;
            for (uint8_t attempt = 0; attempt < 3 && !sent; ++attempt) {
                sent = bleCharacteristic->notify(frame, frame_len);

                if (!sent) {
                    if (xSemaphoreTake(_tx_sem,
                                    pdMS_TO_TICKS(50)) != pdTRUE) {
                        return false;
                    }
                }
            }

            if (!sent) {
                console->printf("Bluetooth: ERROR: Failed TX frame: len=%i\n", frame_len);
                return false;
            }

            tx_seq++;
            offset += chunkLen;
        }

        #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
        console->printf("Bluetooth: DEBUG: TX BLE: len=%d\n", data.size());
        #endif
        this->handle_outgoing(data);
        return true;
    }
};


} // namespace BluetoothInterface
