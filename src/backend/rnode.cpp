/* backend/rnode.cpp
 * RNode protocol realization via KISS protocol and NimBLE library
 *
 * KISS - Keep It Simple, Stupid
 */
#include "rnode.hpp"

#include <Arduino.h>
#include <NimBLEDevice.h>

#include <config.h>
#include <rnode/kiss.h>
#include <rnode/nus.h>
#include <rnode/commands.h>

#include "radio.hpp"
using RDesk_Radio::radio;

namespace RNode {


#pragma region Globals

static NimBLEServer* bleServer                 = nullptr;
static NimBLECharacteristic* bleCharacteristic = nullptr;

static bool deviceConnected = false;
static bool radioEnabled    = false;

static ReticulumBridge::BaseConsole *console = nullptr; // Pointer to parent process console

#pragma endregion // Globals


#pragma region KISS parser

// Variables
static uint8_t kiss_buffer[KISS_BUFFER_SIZE];
static size_t  kiss_bufferIndex = 0;
static bool    kiss_inFrame = false;
static bool    kiss_escapeNext = false;

// Send data via KISS protocol
static void kiss_sendFrame(RNodeCommand command, const uint8_t* payload, size_t payload_len) {
    if (!deviceConnected || bleCharacteristic == nullptr) return;

    uint8_t frame[600];
    size_t idx = 0;
    frame[idx++] = FEND;
    frame[idx++] = (uint8_t)command;

    for (size_t i = 0; i < payload_len; i++) {
        uint8_t b = payload[i];
        if (b == FEND) {
            frame[idx++] = FESC;
            frame[idx++] = TFEND;
        } else if (b == FESC) {
            frame[idx++] = FESC;
            frame[idx++] = TFESC;
        } else {
            frame[idx++] = b;
        }
    }
    frame[idx++] = FEND;

    bleCharacteristic->setValue(frame, idx);
    bleCharacteristic->notify(); // Send

    #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
    console->printf("DEBUG: TX KISS: cmd=0x%02X, len=%d\n", command, (int)idx);
    #endif
}

// Read data via KISS protocol and process it
static void kiss_processFrame(uint8_t* data, size_t len) {
    if (len < 1) return;

    RNodeCommand command = (RNodeCommand)(data[0]);
    uint8_t* payload = data + 1;
    size_t payloadLen = len - 1;

    #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See config.h
    console->printf("DEBUG: RX KISS: cmd=0x%02X, payload_len=%d\n", command, (int)payloadLen);
    #endif

    // Command handler
    switch (command) {
        case RNODECMD_DETECT: {
            if (payloadLen >= 1 && payload[0] == RNODECMD_DETECT_REQ) {
                uint8_t resp = RNODECMD_DETECT_RESP;
                kiss_sendFrame(RNODECMD_DETECT, &resp, 1); // Answer
                console->println("INFO: DETECT command processed");
            }
            break;
        }
        case RNODECMD_RADIO_STATE: {
            if (payloadLen >= 1) {
                radioEnabled = (bool)(payload[0]);
                console->printf("INFO: RADIO now %s\n",
                                 radioEnabled ? "ENABLED" : "DISABLED");
                
                uint8_t state;
                if (radioEnabled) {
                    state = 0x01;
                } else state = 0x00;

                kiss_sendFrame(RNODECMD_RADIO_STATE, &state, 1);
            }
            break;
        }

        case RNODECMD_FREQUENCY: {

            break;
        }

        case RNODECMD_BANDWIDTH: {

            break;
        }

        case RNODECMD_TXPOWER: {

            break;
        }

        case RNODECMD_SF: {

            break;
        }

        case RNODECMD_CR: {

            break;
        }

        case RNODECMD_RADIO_LOCK: {

            break;
        }

        case RNODECMD_READY: {
            kiss_sendFrame(RNODECMD_READY, payload, payloadLen);

            #ifdef VERBOSE // See Kconfig
            console->println("READY command processed. ECHO sent");
            #endif

            break;
        }

        case RNODECMD_DATA: {
            
            break;
        }

        // Information commands
        case RNODECMD_BOARD: {
            uint8_t board = CONFIG_BOARD;
            kiss_sendFrame(RNODECMD_BOARD, &board, 1);

            console->println("INFO: BOARD command processed");

            break;
        }

        case RNODECMD_PLATFORM: {
            uint8_t platform = CONFIG_PLATFORM;
            kiss_sendFrame(RNODECMD_PLATFORM, &platform, 1);

            console->println("INFO: PLATFORM command processed");

            break;
        }

        case RNODECMD_MCU: {
            uint8_t mcu = CONFIG_DEVICE_MCU;
            kiss_sendFrame(RNODECMD_MCU, &mcu, 1);

            console->println("INFO: MCU command processed");

            break;
        }

        case RNODECMD_FW_VERSION: {
            uint8_t fw_version[2] = {CONFIG_RNODE_VERSION_MAJOR, CONFIG_RNODE_VERSION_MINOR};
            kiss_sendFrame(RNODECMD_FW_VERSION, fw_version, 2);

            console->println("INFO: FW_VERSION command processed");

            break;
        }

        default: {
            console->printf("ERROR: Wrong command: 0x%02X\n", command);
            break;
        }
    }
}

#pragma endregion // KISS parser


#pragma region BLE Callbacks
// BLE callbacks classes

// BLE callback handler for RNode
class RNodeCallbacks : public NimBLEServerCallbacks {
    void onConnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo) override {
        deviceConnected = true;
        console->println("INFO: Client connected");

        // Init params for new device
        kiss_bufferIndex = 0;
        kiss_inFrame = false;
        kiss_escapeNext = false;
    }

    void onDisconnect(NimBLEServer* pServer, NimBLEConnInfo& connInfo, int reason) override {
        deviceConnected = false;
        console->println("INFO: Client disconnected");

        // Restart advertising
        NimBLEDevice::startAdvertising();
    }
};

// Characteristic callback handler
class RNodeRxCallbacks : public NimBLECharacteristicCallbacks {
    // Data read handler
    void onWrite(NimBLECharacteristic* pCharacteristic, NimBLEConnInfo& connInfo) override {
        NimBLEAttValue value = pCharacteristic->getValue();
        const uint8_t* data = (const uint8_t*)value.data();
        size_t len = value.length();

        // Process KISS
        for (size_t i = 0; i < len; i++) {
            uint8_t b = data[i];

            if (b == FEND) {
                if (kiss_inFrame && kiss_bufferIndex > 0) {
                    kiss_processFrame(kiss_buffer, kiss_bufferIndex);
                }

                // Begin
                kiss_inFrame = true;
                kiss_bufferIndex = 0;
                kiss_escapeNext = false;
            } else if (kiss_inFrame) {
                if (kiss_escapeNext) {
                    if (b == TFEND) {
                        kiss_buffer[kiss_bufferIndex++] = FEND;
                    } else if (b == TFESC) {
                        kiss_buffer[kiss_bufferIndex++] = FESC;
                    } else {
                        // What is it?
                    }
                    kiss_escapeNext = false;
                } else {
                    if (b == FESC) {
                        kiss_escapeNext = true;
                    } else {
                        if (kiss_bufferIndex < sizeof(kiss_buffer)) {
                            kiss_buffer[kiss_bufferIndex++] = b;
                        }
                    }
                }
            }
        }
    }
};

#pragma endregion // BLE callbacks


#pragma region Functions


/*!
 *  @brief Set new logging console
 *   @param new_console BaseConsole logging console for current mode
 *   @note !!! WARNING !!! SET CONSOLE BEFORE begin() call!
 */
void set_console(ReticulumBridge::BaseConsole *new_console) { console = new_console; }


/*!
 *  @brief Configure and run backend 
 *   @return Status: `true` - completed; `false` - LoRa startup error excepted or set console via set_console() 
 */
bool begin() {
    if (console == nullptr) return false;
    
    // Begin radio if not started
    console->println("INFO: Starting LoRa");
    if (RDesk_Radio::begin() != RDesk_Radio::success) {
        console->println("CRITICAL: Cannot start LoRa!");
        return false;
    }

    console->println("INFO: Starting bluetooth");
    NimBLEDevice::init(CONFIG_RNODE_BLE_NAME); // Must start with "RNode"

    console->println("INFO: Configuring bluetooth");

    bleServer = NimBLEDevice::createServer();
    bleServer->setCallbacks(new RNodeCallbacks()); // Configure callbacks
    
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
    bleRxCharacteristic->setCallbacks(new RNodeRxCallbacks());

    console->println("INFO: Starting bluetooth service");
    bleService->start();

    console->println("INFO: Configuring advertising");
    NimBLEAdvertising* bleAdvertising = NimBLEDevice::getAdvertising();
    bleAdvertising->addServiceUUID(NUS_SERVICE_UUID);
    bleAdvertising->setName(CONFIG_RNODE_BLE_NAME); // Must start with "RNode"

    console->println("INFO: Starting advertising");
    bleAdvertising->start();

    console->println("INFO: RNode mode bootstrap completed");
    console->println("Waiting for connection...");

    return true;
}

/*!
 *  @brief Stop backend normally
 *   @return Status: `true` - completed; `false` - backend not running
 */
bool end() {
    if (bleServer == nullptr) return false;

    console->println("INFO: Sthutting down...");
    console->println("Please, wait");

    // Stop advertising
    NimBLEDevice::stopAdvertising();

    // Disconnect devices
    //if (deviceConnected) {
    //  NimBLEDevice::disconnectAll();
    //}

    // Deinit and dealloc callbacks, servers, objects and etc.
    // NimBLEDevice::deinit(true) automatically disconnects devices
    if (!NimBLEDevice::deinit(true)) {
        console->println("ERROR: Cannot shutdown fully");
        console->println('TIP: Try reboot device (only via "Reboot" in main screen!!!)');
    }

    // Set to NULL pointer for security
    bleServer = nullptr;
    bleCharacteristic = nullptr;

    // Reset values to default
    deviceConnected = false;
    radioEnabled = false;

    // Reset KISS parser
    kiss_bufferIndex = 0;
    kiss_inFrame = false;
    kiss_escapeNext = false;

    // Shutdown, BUT NOT DEINIT radio
    RDesk_Radio::sleep();

    // Remove pointer to console
    console = nullptr;
}

#pragma endregion // Functions


#pragma region Additional functions

bool isDeviceConnected() { return deviceConnected; }
bool getRadioState()     { return radioEnabled; }

#pragma endregion // Additional functions


} // namespace RNode