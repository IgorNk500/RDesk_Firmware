// lora_defaults.h
// LoRa default params (from Kconfig) loader
// CHOICE definitions -> number definitions
#pragma once
#include <config.h>

// Default BandWidth
#ifdef CONFIG_LORA_BW_781
#define CONFIG_LORA_BW 7.81F
#elifdef CONFIG_LORA_BW_1042
#define CONFIG_LORA_BW 10.42F
#elifdef CONFIG_LORA_BW_1563
#define CONFIG_LORA_BW 15.63F
#elifdef CONFIG_LORA_BW_2083
#define CONFIG_LORA_BW 20.83F
#elifdef CONFIG_LORA_BW_3125
#define CONFIG_LORA_BW 31.25F
#elifdef CONFIG_LORA_BW_4167
#define CONFIG_LORA_BW 41.67F
#elifdef CONFIG_LORA_BW_625
#define CONFIG_LORA_BW 62.5F
#elifdef CONFIG_LORA_BW_125
#define CONFIG_LORA_BW 125.0F
#elifdef CONFIG_LORA_BW_250
#define CONFIG_LORA_BW 250.0F
#elifdef CONFIG_LORA_BW_500
#define CONFIG_LORA_BW 500.0F
#endif // Default BandWidth

// Default TCXO Voltage
#ifdef CONFIG_LORA_VOLTAGE_16V
#define CONFIG_LORA_VOLTAGE 1.6F
#elifdef CONFIG_LORA_VOLTAGE_17V
#define CONFIG_LORA_VOLTAGE 1.7F
#elifdef CONFIG_LORA_VOLTAGE_18V
#define CONFIG_LORA_VOLTAGE 1.8F
#elifdef CONFIG_LORA_VOLTAGE_22V
#define CONFIG_LORA_VOLTAGE 2.2F
#elifdef CONFIG_LORA_VOLTAGE_24V
#define CONFIG_LORA_VOLTAGE 2.4F
#elifdef CONFIG_LORA_VOLTAGE_27V
#define CONFIG_LORA_VOLTAGE 2.7F
#elifdef CONFIG_LORA_VOLTAGE_3V
#define CONFIG_LORA_VOLTAGE 3.0F
#elifdef CONFIG_LORA_VOLTAGE_33V
#define CONFIG_LORA_VOLTAGE 3.3F
#warning TCXO power: 3.3V. Make sure you power the module with a higher (>200 mV) voltage! 5V for VDD recommended
#endif // Default TCXO Voltage

// Reticulum zone
#ifdef CONFIG_RETICULUM_ZONE_EUROPE
#define RETICULUM_FREQUENCY 867.2F
#elifdef CONFIG_RETICULUM_ZONE_USA
#define RETICULUM_FREQUENCY 915.0F
#endif
