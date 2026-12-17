// radio.hpp: header for radio.cpp
// SX1262 LoRa module driver for Reticulum Bridge (RDesk)
// Based on RadioLib
// Copyright (c) 2026 IgorNk500
#pragma once

#include <SPI.h>
#include <RadioLib.h>

#ifndef EXTERN
#define EXTERN extern
#endif

namespace RDesk_Radio {
    inline constexpr int16_t success = RADIOLIB_ERR_NONE;


    EXTERN bool status         = false; // false - not initialized; true - initialized, but can be error
    EXTERN bool standby_status = false; // false - in sleep; true - ready or standby

    EXTERN SPIClass interface; // SPI Interface
    EXTERN Module module;      // Low-level hardware class
    EXTERN SX1262 radio;       // SX1262 Driver

    /*! 
     *  @brief Startup FEM, SPI and SX1262
     *   @returns SX1252 driver exit code; RADIOLIB_ERR_NONE or (0) - success
     */
    EXTERN int16_t begin();

    /*!
     *  @brief Disable FEM and module
     *   @returns Status: `true` - completed; `false` - begin via `begin()` or startup module via `standby()`
     */
    EXTERN bool sleep();

    /*!
     *  @brief Disable FEM and module
     *   @returns Status: `true` - completed; `false` - begin via `begin()` or disable module via `sleep()`
     */
    EXTERN bool standby();

} // namespace RDesk_Radio