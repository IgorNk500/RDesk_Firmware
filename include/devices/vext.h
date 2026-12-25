// vext.h
// VEXT line controller for Heltec WiFi LoRa 32 V4 and V3
#pragma once


#if defined(HELTEC_WIFI_LORA_32_V4) || defined(HELTEC_WIFI_LORA_32_V4_R8) || defined(HELTEC_WIFI_LORA_32_V3)

#include <Arduino.h>

#ifdef HELTEC_WIFI_LORA_32_V4_R8
// R8 revision
#define VEXT_PIN 40
#else
#define VEXT_PIN 36
#endif

// Prepare VEXT pin
inline void vext_begin() {
    pinMode(VEXT_PIN, OUTPUT);
}

// Enable VEXT line
inline void vext_enable() {
    digitalWrite(VEXT_PIN, LOW);
    delay(50); // Stab
}

// Disable VEXT line
inline void vext_disable() {
    digitalWrite(VEXT_PIN, HIGH);
    delay(50); // Stab
}

#else // defined(HELTEC_WIFI_LORA_32_V4) || defined(HELTEC_WIFI_LORA_32_V4_R8) || defined(HELTEC_WIFI_LORA_32_V3)
// Props

// Prepare VEXT pin
inline void vext_begin() {}

// Enable VEXT line
inline void vext_enable() {}

// Disable VEXT line
inline void vext_disable() {}

#endif // defined(HELTEC_WIFI_LORA_32_V4) || defined(HELTEC_WIFI_LORA_32_V4_R8) || defined(HELTEC_WIFI_LORA_32_V3)
