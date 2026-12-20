# Configs

**Apply any config via `make defconfig_CONFIG`.** Example for `debug_03C`:

```bash
make defconfig_debug_03C
```

## Configs table

**There are all configs:**

| **Name**                         | Target device            | Verbose | microReticulum debug | Display I2C address     |
| -------------------------------- | ------------------------ | ------- | -------------------- | ----------------------- |
| defconfig                        | Generic ESP32            | ❌      | ❌                   |  `0x3D`                 |
| defconfig_03C                    | Generic ESP32            | ❌      | ❌                   |  `0x3C`                 |
| verbose                          | Generic ESP32            | ✅      | ❌                   |  `0x3D`                 |
| verbose_03C                      | Generic ESP32            | ✅      | ❌                   |  `0x3C`                 |
| debug                            | Generic ESP32            | ✅      | ✅                   |  `0x3D`                 |
| debug_03C                        | Generic ESP32            | ✅      | ✅                   |  `0x3C`                 |
| heltec_wifi_lora_32_V4_2         | Heltec WiFi LoRa 32 V4.2 | ❌      | ❌                   |  `0x3C`                 |
| heltec_wifi_lora_32_V4_2_verbose | Heltec WiFi LoRa 32 V4.2 | ✅      | ❌                   |  `0x3C`                 |
| heltec_wifi_lora_32_V4_2_debug   | Heltec WiFi LoRa 32 V4.2 | ✅      | ✅                   |  `0x3C`                 |
| heltec_wifi_lora_32_V4_3         | Heltec WiFi LoRa 32 V4.3 | ❌      | ❌                   |  `0x3C`                 |
| heltec_wifi_lora_32_V4_3_verbose | Heltec WiFi LoRa 32 V4.3 | ✅      | ❌                   |  `0x3C`                 |
| heltec_wifi_lora_32_V4_3_debug   | Heltec WiFi LoRa 32 V4.3 | ✅      | ✅                   |  `0x3C`                 |

### About display I2C address

Original displays use the address `0x3D`. If you have a non-original display *(with the address `0x3C`)*, select the configuration ending in `_03C`.
