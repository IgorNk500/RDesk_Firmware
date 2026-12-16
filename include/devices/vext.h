// vext.h
// VEXT line controller for Heltec WiFi LoRa 32 V4 and V3
#ifndef _VEXT_H
#define _VEXT_H


#if defined(HELTEC_WIFI_LORA_32_V4) || defined(HELTEC_WIFI_LORA_32_V3)

#include <Arduino.h>
#define VEXT_PIN 36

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

#else // defined(HELTEC_WIFI_LORA_32_V4) || defined(HELTEC_WIFI_LORA_32_V3)
// Props

// Prepare VEXT pin
inline void vext_begin() {}

// Enable VEXT line
inline void vext_enable() {}

// Disable VEXT line
inline void vext_disable() {}

#endif // defined(HELTEC_WIFI_LORA_32_V4) || defined(HELTEC_WIFI_LORA_32_V3)


#endif // _VEXT_H