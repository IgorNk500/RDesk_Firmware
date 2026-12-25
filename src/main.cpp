/*
 * main.cpp: Main code file
 *
 * RDesk (Reticulum Bridge): Bridge for Reticulum, Reticulum Chat and RNode integration
 * 
 * Links:
 *     + GitHub Repository: https://github.com/IgorNk500/RDesk_Firmware
 *     + Github Project:    
 *     + Documentation:     https://github.com/IgorNk500/RDesk_Firmware/wiki
 *     + Issues:            https://github.com/IgorNk500/RDesk_Firmware/issues
 *     + Github Releases:   https://github.com/IgorNk500/RDesk_Firmware/releases
 * 
 * 
 * RDesk (Reticulum Bridge) is licensed under the Apache License 2.0
 * 
 * Copyright 2026 IgorNk500
 * 
 * See LICENSE, NOTICE and COPYRIGHT.md files
 */
#include <Arduino.h>
#include <esp_sleep.h>
#include <optional>

#pragma region Includes
// Auto-generated from Makefile config
#include <config.h>

// VERSION define configured in platformio.ini. But we need use version_overwrite.h just in case
#include <version_overwrite.h>

// ui_specials.h for versionise() and logging macroses
#include <ui_specials.h>

///// DEVICES INCLUDES /////

// Display driver. Based on Adafruit SSD1306
#include <devices/display.h>

// VEXT controller for Heltec WiFi LoRa 32 V4 and V3 boards
#include <devices/vext.h>

// Wakeup from Deep Sleep pin
#include <devices/wakeup.h>

#if PIN_WAKEUP != GPIO_NUM_0
// RTC pins pullup/pulldown functions
#include <driver/rtc_io.h>
#endif

////////////////////////////

///// USER INTERFACE AND ETC. INCLUDES /////

// SmoothUI wrapper
#include <smooth.h>

// Initialization console
#include "preloader/PreloaderConsole.hpp"

// Main UI entry
#include "ui/main.hpp"

////////////////////////////////////////////

///// RETICULUM AND RNODE BACKENDS /////



////////////////////////////////////////

#pragma endregion // Includes

using ReticulumBridge::Preloader::PreloaderConsole;

// Main UI class
std::optional<SmoothUI> ui;

// UI controls
#ifdef CONFIG_CONTROLS_ENCODER
std::optional<SmoothEncoder> knob;
#elifdef CONFIG_CONTROLS_JOYSTICK
std::optional<SmoothJoystick> knob;
#elifdef CONFIG_CONTROLS_BUTTONS
std::optional<SmoothButtons> knob;
#endif

// LoRa module
//EByte_E32 lora;

// One-time initialization
void setup() {
    // Preloader BEGIN

    // STEP 1: Initialize serial for debug
    Serial.begin(CONFIG_SERIAL_SPEED);

    // STEP 2: Print debug info
    Serial.println("Reticulum Bridge. " versionize(VERSION));
    Serial.print('\n');

    Serial.println(log_info("Bootstrapping..."));

    Serial.println(log_info("Initializing RTC"));
#if PIN_WAKEUP != GPIO_NUM_0
    // Enable pullup and disable pulldown for custom pins. GPIO 0 consists PHYSICAL resistor
    rtc_gpio_pullup_en(PIN_WAKEUP);
    rtc_gpio_pulldown_dis(PIN_WAKEUP);
#endif
    esp_sleep_enable_ext0_wakeup(PIN_WAKEUP, 0);

    // STEP 3: Initialize wire and display
    Serial.println(log_info("Initializing the display"));

    vext_begin();
    vext_enable();

    Wire.begin(CONFIG_PIN_DISPLAY_SDA, CONFIG_PIN_DISPLAY_SCL);
    
    //Wire.setClock(CONFIG_DISPLAY_SPEED); // Set wire speed
    Serial.println(log_info("DISPLAY SPEED: " TO_STR(CONFIG_DISPLAY_SPEED)));

    if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        Serial.println(log_critical("Cannot initialize the display!"));
        for (;;); // Loop forever
    }

    #if defined(CONFIG_DISPLAY_SPLASH) && (CONFIG_DISPLAY_SPLASH != 0)
    // Show Adafruit splash
    display.display();
    delay(CONFIG_DISPLAY_SPLASH);
    #endif

    // Clear the buffer
    display.clearDisplay();

    Serial.println(log_info("Display init completed"));

    // STEP 4: Prepare for hardware init
    {
    Serial.println(log_info("Initializing Preloader"));
    PreloaderConsole pconsole(&display);

    // Show info
    pconsole.println("Reticulum Bridge. " versionize(VERSION));
    
    // STEP 5: Initialize LoRa
    //Serial.println(log_info("Running LoRa"));
    pconsole.println(log_info("Running LoRa"));
    //Serial.println(log_info("LoRa init completed."));
    pconsole.println(log_info("LoRa init completed."));

    // STEP 6: Init UI controls
    //Serial.println(log_info("Running controls"));
    pconsole.println(log_info("Running controls"));
#ifdef CONFIG_CONTROLS_ENCODER
    knob.emplace(CONFIG_PIN_ENCODER_CLK, CONFIG_PIN_ENCODER_DT, CONFIG_PIN_ENCODER_SW);
#elifdef CONFIG_CONTROLS_JOYSTICK
    knob.emplace();
#elifdef CONFIG_CONTROLS_BUTTONS
    knob.emplace(CONFIG_PIN_BUTTONS_UP, CONFIG_PIN_BUTTONS_DOWN, CONFIG_PIN_BUTTONS_OK, CONFIG_PIN_BUTTONS_BACK);
#endif
    knob->begin();

    // STEP 7: Init UI
    //Serial.println(log_info("Running UI"));
    pconsole.println(log_info("Running UI"));

    } // Deallocate PreloaderConsole
    
    // Run UI
    ui.emplace(&display, true, DisplayFunctions::get_buffer(), DisplayFunctions::push);
    ui->begin(&ReticulumBridge::mainMenu, &*knob);

    Serial.println("UI init completed.");
    Serial.println("Bootstrap completed.");

    // Preloader END
}

// Program loop
void loop() {
    // Update UI
    ui->update();
}
