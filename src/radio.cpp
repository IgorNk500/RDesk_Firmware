// radio.cpp
// SX1262 LoRa module driver for Reticulum Bridge (RDesk)
// Based on RadioLib
// Copyright (c) 2026 IgorNk500
#include "radio.hpp"

#include <lora_defaults.h>
#include <devices/fem.h>

namespace RDesk_Radio {
    bool status         = false; // false - not initialized; true - initialized, but can be error
    bool standby_status = false; // false - in sleep; true - ready or standby

    SPIClass interface(FSPI);

    Module module(CONFIG_PIN_LORA_NSS, CONFIG_PIN_LORA_DIO1, CONFIG_PIN_LORA_RST, CONFIG_PIN_LORA_BUSY, interface);
    SX1262 radio(&module); // New syntax; Use latest version of RadioLib

    
    /*! 
     *  @brief Startup FEM, SPI and SX1262
     *   @returns SX1262 driver exit code; RADIOLIB_ERR_NONE or (0) - success
     */
    int16_t begin() {
        // Startup FEM
        fem_begin();
        fem_enable();

        if (!status) {
            // Startup SPI
            interface.begin(CONFIG_PIN_LORA_SCK, CONFIG_PIN_LORA_MISO, CONFIG_PIN_LORA_MOSI, CONFIG_PIN_LORA_NSS);

            // Startup LoRa
            status = true;
            standby_status = true;
            return radio.begin((float)CONFIG_LORA_FREQUENCY,
                            CONFIG_LORA_BW,
                            CONFIG_LORA_SF, 
                            CONFIG_LORA_CR,
                            RADIOLIB_SX126X_SYNC_WORD_PRIVATE, // Private, because public only for LoRaWAN. Reticulum isnt LoRaWAN
                            CONFIG_LORA_POWER,
                            CONFIG_LORA_PL,
                            CONFIG_LORA_VOLTAGE
                            );
        } else return RDesk_Radio::success; // The module was initialized previously
    }

    /*!
     *  @brief Disable FEM and module
     *   @returns Status: `true` - completed; `false` - begin via `begin()` or startup module via `standby()`
     */
    bool sleep() {
        if (!status || !standby_status) return false;

        fem_disable();
        radio.sleep();

        standby_status = false;
        return true;
    }

    /*!
     *  @brief Disable FEM and module
     *   @returns Status: `true` - completed; `false` - begin via `begin()` or disable module via `sleep()`
     */
    bool standby() {
        if (!status || standby_status) return false;

        fem_enable();
        radio.standby();

        standby_status = true;
        return true;
    }

} // namespace RDesk_Radio