// EByte E32 433T30D LoRa module driver
// Made for C++
// Copyright (c) 2026 IgorNk500
#ifndef _EBYTE_E32_H
#define _EBYTE_E32_H
#include <Arduino.h>
#include <devices/pins.h>

#include <config.h>

#pragma region Driver

// EByte E32 LoRa driver. Works via Serial2
class EByte_E32 {
public:
    constexpr static pin_t pin_aux = LORA_AUX; // INPUT; status pin
    constexpr static pin_t pin_m0  = LORA_M0; // OUTPUT; sleep 0 pin 
    constexpr static pin_t pin_m1  = LORA_M1; // OUTPUT; sleep 1 pin

    bool mode; // true - ready; false - in sleep

    // Construct class and initialize device
    EByte_E32() : mode(false) {
        // Configure pin modes
        pinMode(pin_m0, OUTPUT);
        pinMode(pin_m1, OUTPUT);
        pinMode(pin_aux, INPUT);
        
        // Wait for module init end
        wait_for_ready();

        // Set module ready
        set_ready();

        // Begin serial session
        Serial2.begin(EBYTE_E32_BOD, EBYTE_E32_SERIAL_MODE, LORA_TXD, LORA_RXD);
    }

    // Set SLEEP mode
    bool set_sleep() {
        if (mode) {
            digitalWrite(pin_m0, HIGH);
            digitalWrite(pin_m1, HIGH);
            this->mode = false;
            return true;
        } else return false;
    }

    // Set READY mode
    bool set_ready() {
        if (!mode) {
            digitalWrite(pin_m0, LOW);
            digitalWrite(pin_m1, LOW);
            this->mode = true;
            return true;
        } else return false;
    }

    // Wait for module ready
    void wait_for_ready() const {
        if (digitalRead(pin_aux) == LOW) {
            while (digitalRead(pin_aux) == LOW) {
                delay(1);
            }
            delay(EBYTE_E32_STAB_PAUSE); // Stabilization
        }
    }

    // Write string data to the module
    bool println(const String message) const {
        if (mode) {
            wait_for_ready();
            Serial2.println(message);
            Serial2.flush();
            wait_for_ready();
            return true;
        } else return false;
    }

    // Read one
    int read() const {
        if (mode && Serial2.available()) {
            return Serial2.read();
        } else return -1;
    }

    // Read one and write to the buffer
    bool read_ptr(int *buffer) const {
        if (mode && Serial2.available()) {
            *buffer = Serial2.read();
            return true;
        } else return false;
    }

    // Read all data; return empty string if device isnt ready
    String readAll() const {
        if (mode && Serial2.available()) {
            delay(EBYTE_E32_PREREAD_PAUSE);
            String result;

            while (Serial2.available()) {
                result += (char)Serial2.read(); // Read one symbol
            }
            return result;
        } else return (String)"";
    }

    // Read all data and write this to the buffer
    bool readAll_ptr(String *buffer) const {
        if (mode && Serial2.available()) {
            delay(EBYTE_E32_PREREAD_PAUSE);

            while (Serial2.available()) {
                *buffer += (char)Serial2.read(); // Read one symbol
            }
            return true;
        } else return false;
    }
};

// Alias
using ebyte_e32_t = EByte_E32;

#pragma endregion


#endif // _EBYTE_E32_H