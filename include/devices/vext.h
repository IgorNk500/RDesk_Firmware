// vext.h
// VEXT line controller for Heltec WiFi LoRa 32 V4 and V3
#if !defined(_VEXT_H) && (defined(HELTEC_WIFI_LORA_32_V4) || defined(HELTEC_WIFI_LORA_32_V3))
#define _VEXT_H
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

#elif !defined(_VEXT_H)
#define _VEXT_H
// Props

// Prepare VEXT pin
inline void vext_begin() {}

// Enable VEXT line
inline void vext_enable() {}

// Disable VEXT line
inline void vext_disable() {}

#endif // _VEXT_H