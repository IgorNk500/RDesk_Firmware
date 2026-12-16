// devices/fem.h
// FEM and LNA amplifier controller
#ifndef _FEM_H
#define _FEM_H
#include <Arduino.h>
#include <config.h>

#if defined(CONFIG_LORA_FEM_ENABLED) && CONFIG_LORA_FEM_ENABLED == 1

// Prepare FEM and LNA pins
inline void fem_begin() {
    pinMode(CONFIG_PIN_LORA_FEM_PWR, OUTPUT);
    pinMode(CONFIG_PIN_LORA_FEM_EN, OUTPUT);
    pinMode(CONFIG_PIN_LORA_FEM_PA, OUTPUT);
}

// Enable FEM
inline void fem_enable() {
    digitalWrite(CONFIG_PIN_LORA_FEM_PWR, HIGH);
    digitalWrite(CONFIG_PIN_LORA_FEM_EN, HIGH);
    digitalWrite(CONFIG_PIN_LORA_FEM_PA, HIGH);
}

// Disable FEM
inline void fem_disable() {
    digitalWrite(CONFIG_PIN_LORA_FEM_PWR, LOW);
    digitalWrite(CONFIG_PIN_LORA_FEM_EN, LOW);
    digitalWrite(CONFIG_PIN_LORA_FEM_PA, LOW);
}

#else // defined(CONFIG_LORA_FEM_ENABLED) && CONFIG_LORA_FEM_ENABLED == 1
// Props

// Prepare FEM and LNA pins
inline void fem_begin() {}

// Enable FEM
inline void fem_enable() {}

// Disable FEM
inline void fem_disable() {}

#endif // defined(CONFIG_LORA_FEM_ENABLED) && CONFIG_LORA_FEM_ENABLED == 1

#endif // _FEM_H