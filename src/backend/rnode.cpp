/* backend/rnode.cpp
 * RNode protocol realization via KISS protocol and NimBLE library
 *
 * KISS - Keep It Simple, Stupid
 */
#include "rnode.hpp"

#include <Arduino.h>
#include <NimBLEDevice.h>
#include <FreeRTOS.h>

#include <config.h>
#include <rnode/kiss.h>
#include <rnode/nus.h>
#include <rnode/commands.h>
#include <rnode/queue.h>
#include <rnode/stats.h>

#include "radio.hpp"
using RDesk_Radio::radio;

#define RADIO_TASK_DELAY 5 // ms
#define RADIO_TASK_STACK_SIZE 4096

namespace RNode {


#pragma region Globals

static NimBLEServer* bleServer                 = nullptr;
static NimBLECharacteristic* bleCharacteristic = nullptr;

volatile static bool deviceConnected = false;
//static bool radioEnabled    = false;

static ReticulumBridge::BaseConsole *console = nullptr; // Pointer to parent process console

// QUEUE //
static RNode::Command queue[CONFIG_RNODE_CMD_STACK_SIZE];
static portMUX_TYPE queue_mux = portMUX_INITIALIZER_UNLOCKED; // Critical queue blocker
volatile static size_t queue_head = 0;                        // Write position
volatile static size_t queue_tail = 0;                        // Read position

// STATS //
static RNode::Stats stats;

#pragma endregion // Globals

/*
#pragma region Function definitions

static void kiss_sendFrame(RNodeCommand command, const uint8_t* payload, size_t payload_len);

#pragma endregion
*/


#pragma region Radio read interrupt

volatile static bool dataReady = false;
volatile static bool radio_receive_enable = true;

static void IRAM_ATTR radio_receive() {
    if (!radio_receive_enable) return;
    dataReady = true;
}

#pragma endregion


#pragma region Queue

/// @brief   Write command to queue
/// @returns Status: `true` - completed; `false` - queue full
bool command_enqueue(RNodeCommand command, const uint8_t* payload, size_t len) {
    portENTER_CRITICAL(&queue_mux);

    size_t next = (queue_head + 1) % CONFIG_RNODE_CMD_QUEUE_SIZE;
    if (next == queue_tail) {
        console->printf("ERROR: Queue overflow; Cannot execute 0x%02X command\n", command);
        portEXIT_CRITICAL(&queue_mux);
        return false;
    }
    queue[queue_head].command = command;
    size_t copyLen = (len > RADIOLIB_SX126X_MAX_PACKET_LENGTH) ? RADIOLIB_SX126X_MAX_PACKET_LENGTH : len;
    memcpy(queue[queue_head].payload, payload, copyLen);
    queue[queue_head].payloadLen = copyLen;
    queue_head = next;

    portEXIT_CRITICAL(&queue_mux);
    return true;
}

/// @brief   Remove command from queue
/// @returns Status: `true` - completed; `false` - queue full
bool command_dequeue(RNode::Command* out) {
    if (queue_tail == queue_head) return false;

    portENTER_CRITICAL(&queue_mux);

    *out = queue[queue_tail];
    queue_tail = (queue_tail + 1) % CONFIG_RNODE_CMD_QUEUE_SIZE;

    portEXIT_CRITICAL(&queue_mux);
    return true;
}

#pragma endregion


#pragma region Queue processing

void queue_process() {
    RNode::Command cmd;

    // Queue process loop
    while (command_dequeue(&cmd)) {
        switch (cmd.command) {
            // Set radio state
            case RNODECMD_RADIO_STATE: {
                if (cmd.payload_len >= 1) {
                    bool radioEnabled_old = stats.radioEnabled;
                    stats.radioEnabled = (cmd.payload[0] != 0);
                    
                    if (stats.radioEnabled != radioEnabled_old) {
                        if (stats.radioEnabled) {
                            radio.startReceive();
                        } else {
                            radio.standby(); // not RNode_Radio:standby()
                        }
                    }

                    uint8_t state = stats.radioEnabled ? 1 : 0;
                    kiss_sendFrame(RNODECMD_RADIO_STATE, &state, 1);
                }
                break;
            }

            // Set frequency
            case RNODECMD_FREQUENCY: {
                if (cmd.payload_len >= 4) {
                    uint32_t hz = ((uint32_t)cmd.payload[0] << 24) |
                                  ((uint32_t)cmd.payload[1] << 16) |
                                  ((uint32_t)cmd.payload[2] << 8)  |
                                   (uint32_t)cmd.payload[3];
                    short status = radio.setFrequency(hz / 1000000); // Hz -> MHz
                    if (status == RADIOLIB_ERR_INVALID_FREQUENCY || status == RADIOLIB_ERR_INVALID_FREQUENCY_DEVIATION) {
                        console->printf("ERROR: Invalid frequency: %i Hz\n", hz);
                        const uint8_t err = RNODECMD_ERROR_TXFAILED;
                        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                    } else if (status != RDesk_Radio::success) {
                        console->printf("ERROR: Unknown RadioLib error in TX: %i\n", status);
                        const uint8_t err = RNODECMD_ERROR_TXFAILED;
                        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                    }
                }
                break;
            }

            // Set BandWidth
            case RNODECMD_BANDWIDTH: {
                if (cmd.payload_len >= 4) {
                    uint32_t hz = ((uint32_t)cmd.payload[0] << 24) |
                                  ((uint32_t)cmd.payload[1] << 16) |
                                  ((uint32_t)cmd.payload[2] << 8)  |
                                   (uint32_t)cmd.payload[3];
                    short status = radio.setBandwidth(hz / 1000); // Hz -> kHz
                    if (status == RADIOLIB_ERR_INVALID_BANDWIDTH) {
                        console->printf("ERROR: Invalid bandwidth: %i Hz\n", hz);
                        const uint8_t err = RNODECMD_ERROR_TXFAILED;
                        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                    } else if (status != RDesk_Radio::success) {
                        console->printf("ERROR: Unknown RadioLib error in TX: %i\n", status);
                        const uint8_t err = RNODECMD_ERROR_TXFAILED;
                        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                    }
                }
                break;
            }

            // Set Spreading Factor
            case RNODECMD_SF: {
                if (cmd.payload_len >= 1) {
                    short status = radio.setSpreadingFactor(cmd.payload[0]);
                    if (status == RADIOLIB_ERR_INVALID_SPREADING_FACTOR) {
                        console->printf("ERROR: Invalid spreading factor: %i\n", cmd.payload[0]);
                        const uint8_t err = RNODECMD_ERROR_TXFAILED;
                        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                    } else if (status != RDesk_Radio::success) {
                        console->printf("ERROR: Unknown RadioLib error in TX: %i\n", status);
                        const uint8_t err = RNODECMD_ERROR_TXFAILED;
                        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                    }
                }
                break;
            }

            // Set Coding Rate
            case RNODECMD_CR: {
                if (cmd.payload_len >= 1) {
                    short status = radio.setCodingRate(cmd.payload[0]);
                    if (status == RADIOLIB_ERR_INVALID_CODING_RATE) {
                        console->printf("ERROR: Invalid coding rate: %i\n", cmd.payload[0]);
                        const uint8_t err = RNODECMD_ERROR_TXFAILED;
                        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                    } else if (status != RDesk_Radio::success) {
                        console->printf("ERROR: Unknown RadioLib error in TX: %i\n", status);
                        const uint8_t err = RNODECMD_ERROR_TXFAILED;
                        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                    }
                }
                break;
            }

            // Set Output power
            case RNODECMD_TXPOWER: {
                if (cmd.payload_len >= 1) {
                    short status = radio.setOutputPower((int8_t)cmd.payload[0]);
                    if (status == RADIOLIB_ERR_INVALID_OUTPUT_POWER) {
                        console->printf("ERROR: Invalid output power: %i\n", (int8_t)cmd.payload[0]);
                        const uint8_t err = RNODECMD_ERROR_TXFAILED;
                        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                    } else if (status != RDesk_Radio::success) {
                        console->printf("ERROR: Unknown RadioLib error in TX: %i\n", status);
                        const uint8_t err = RNODECMD_ERROR_TXFAILED;
                        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                    }
                }
                break;
            }

            case RNODECMD_IMPLICIT: {
                if (cmd.payload_len >= 1) {
                    size_t len = cmd.payload[0];
                    if (len > 0) {
                        // Implicit mode
                        short state = radio.implicitHeader(len);

                        if (state = RDesk_Radio::success) {
                            console->printf("INFO: Implicit mode enabled. Packet length: %d bytes\n", len);
                        } else {
                            console->printf("ERROR: while enabling implicit mode: %i\n", state);
                            const uint8_t err = RNODECMD_ERROR_TXFAILED;
                            kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                        }
                    } else {
                        // Explicit mode
                        short state = radio.explicitHeader();

                        if (state = RDesk_Radio::success) {
                            console->println("INFO: Implicit mode disabled");
                        } else {
                            console->printf("ERROR: while disabling implicit mode: %i\n", state);
                            const uint8_t err = RNODECMD_ERROR_TXFAILED;
                            kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                        }
                    }
                }
                break;
            }

            case RNODECMD_DATA: {
                if (!stats.radioEnabled) {
                    console->println("WARN: Cannot send data while radio disabled");
                    break;
                }

                radio_receive_enable = false; // disable radio_receive
                short status = radio.startTransmit(cmd.payload, cmd.payload_len);

                if (status == RDesk_Radio::success) {
                    radio_receive_enable = true; // enable radio_receive

                    stats.txCount++;

                    // Flow control
                    kiss_sendFrame(RNODECMD_READY, nullptr, 0);
                } else {
                    radio_receive_enable = true; // enable radio_receive

                    #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
                    console->println("ERROR: Cannot TX");
                    #endif
                    const uint8_t err = RNODECMD_ERROR_TXFAILED;
                    kiss_sendFrame(RNODECMD_ERROR, &err, 1);
                }

                break;
            }
        }
    }
}

void radio_poll() {
    if (!dataReady || !stats.radioEnabled || deviceConnected) return;
    dataReady = false;

    size_t len = radio.getPacketLength();
    if (len == 0 || len > RADIOLIB_SX126X_MAX_PACKET_LENGTH) return;
    uint8_t buf[RADIOLIB_SX126X_MAX_PACKET_LENGTH];

    short status = radio.readData(buf, len);
    if (status == RADIOLIB_ERR_NONE) {
        float rssi = radio.getRSSI(); // dBm
        float snr  = radio.getSNR();  // dB

        // Update stats
        stats.rxCount++;
        stats.lastRssi = rssi;
        stats.lastSnr  = snr;

        int8_t rssiRaw = (int8_t)rssi;
        kiss_sendFrame(RNODECMD_STAT_RSSI, (uint8_t*)&rssiRaw, 1);

        int8_t snrRaw = (int8_t)(snr * 4.0f);
        kiss_sendFrame(RNODECMD_STAT_SNR, (uint8_t*)&snrRaw, 1);


        // Send data
        kiss_sendFrame(RNODECMD_DATA, buf, len);
    } else if (status == RADIOLIB_ERR_RX_TIMEOUT) {
        #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
        console->println("ERROR: RX packet timeout");
        #endif
        const uint8_t err = RNODECMD_ERROR_MODEM_TIMEOUT;
        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
    } else {
        console->printf("ERROR: Unknown RadioLib error in RX: %i\n", status);
        const uint8_t err = RNODECMD_ERROR_MODEM_TIMEOUT;
        kiss_sendFrame(RNODECMD_ERROR, &err, 1);
    }

    // Restart reciveing
    //radio.startReceive();
}

#pragma endregion


#pragma region Queue thread

volatile static bool queueThreadRunning = true;

void radio_task(void *pvParameters) {
    while (queueThreadRunning) {
        queue_process();
        radio_poll();
        vTaskDelay(pdMS_TO_TICKS(RADIO_TASK_DELAY));
    }
    vTaskDelete(NULL);
}

#pragma endregion


#pragma region KISS parser

// Variables
static uint8_t kiss_buffer[CONFIG_KISS_BUFFER_SIZE];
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

    #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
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

/*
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
*/

        case RNODECMD_READY: {
            kiss_sendFrame(RNODECMD_READY, payload, payloadLen);

            #ifdef VERBOSE // See Kconfig
            console->println("READY command processed. ECHO sent");
            #endif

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

        // Stat commands
        case RNODECMD_STAT_RX: {
            // 4 bytes buffer - RNode format
            uint8_t buf[4] = {
                (uint8_t)(stats.rxCount >> 24), (uint8_t)(stats.rxCount >> 16),
                (uint8_t)(stats.rxCount >> 8),  (uint8_t)(stats.rxCount)
            };
            kiss_sendFrame(RNODECMD_STAT_RX, buf, 4);

            #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
            console->println("DEBUG: STAT_RX command processed");
            console->printf("DEBUG: RX: %i\n", stats.rxCount);
            #endif

            break;
        }

        case RNODECMD_STAT_TX: {
            // 4 bytes buffer - RNode format
            uint8_t buf[4] = {
                (uint8_t)(stats.txCount >> 24), (uint8_t)(stats.txCount >> 16),
                (uint8_t)(stats.txCount >> 8),  (uint8_t)(stats.txCount)
            };
            kiss_sendFrame(RNODECMD_STAT_TX, buf, 4);

            #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
            console->println("DEBUG: STAT_TX command processed");
            console->printf("DEBUG: TX: %i\n", stats.txCount);
            #endif
            
            break;
        }

        case RNODECMD_STAT_RSSI: {
            uint8_t buf = (int8_t)stats.lastRssi;
            kiss_sendFrame(RNODECMD_STAT_RSSI, &buf, 1);

            #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
            console->println("DEBUG: STAT_RSSI command processed");
            console->printf("DEBUG: LAST RSSI: %i\n", stats.lastRssi);
            #endif

            break;
        }

        case RNODECMD_STAT_SNR: {
            // SNR = int8 * 4 (1/4 dB)
            int8_t snrQ = (int8_t)(stats.lastSnr * 4.0f);
            kiss_sendFrame(RNODECMD_STAT_SNR, (uint8_t*)&snrQ, 1);

            #if defined(CONFIG_VERBOSE) && CONFIG_VERBOSE == 1 // See Kconfig
            console->println("DEBUG: STAT_SNR command processed");
            console->printf("DEBUG: LAST SNR: %i\n", stats.lastSnr);
            #endif

            break;
        }

        // LoRa operate commands
        case RNODECMD_RADIO_STATE:
        case RNODECMD_FREQUENCY:
        case RNODECMD_BANDWIDTH:
        case RNODECMD_SF:
        case RNODECMD_CR:
        case RNODECMD_TXPOWER:
        case RNODECMD_RADIO_LOCK:
        case RNODECMD_IMPLICIT:
        case RNODECMD_DATA: {
            if (!command_enqueue(command, payload, payloadLen)) {
                // Queue full
                uint8_t err = RNODECMD_ERROR_QUEUE_FULL;
                kiss_sendFrame(RNODECMD_ERROR, &err, 1);
            }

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

    console->println("INFO: Starting LoRa backend");
    radio.setPacketReceivedAction(radio_receive);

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

    console->println("INFO: Starting radio thread");
    xTaskCreatePinnedToCore(
        radio_task,            // Task function
        "RNode backend",       // Debug name
        RADIO_TASK_STACK_SIZE, // Stack size
        NULL,                  // Parameters
        1,                     // Priority
        NULL,                  // Handler
        1                      // Core (1 - second)
    );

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
    //radioEnabled = false;
    dataReady = false;
    radio_receive_enable = true;

    // Reset stats and queue
    queue_head = 0;
    queue_tail = 0;
    stats = RNode::Stats();
    

    // Reset KISS parser
    kiss_bufferIndex = 0;
    kiss_inFrame = false;
    kiss_escapeNext = false;

    // Stop backend
    queueThreadRunning = false;
    radio.clearPacketReceivedAction();

    // Shutdown, BUT NOT DEINIT radio
    RDesk_Radio::sleep();

    // Remove pointer to console
    console = nullptr;
}

#pragma endregion // Functions


#pragma region Additional functions

bool isDeviceConnected() { return deviceConnected; }
bool getRadioState()     { return stats.radioEnabled; }

#pragma endregion // Additional functions


} // namespace RNode
