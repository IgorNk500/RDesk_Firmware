# Configs

**Apply any config via `make defconfig_CONFIG`.** Example for `debug_03C`:

```bash
make defconfig_debug_03C
```

## Configs table

**There are all configs:**

| **Name**                         | Target device            | Verbose | microReticulum debug | Display I2C address |
| -------------------------------- | ------------------------ | ------- | -------------------- | ------------------- |
| defconfig                        | Generic ESP32            | ❌      | ❌                   |  03D                |
| defconfig_03C                    | Generic ESP32            | ❌      | ❌                   |  03C                |
| verbose                          | Generic ESP32            | ✅      | ❌                   |  03D                |
| verbose_03C                      | Generic ESP32            | ✅      | ❌                   |  03C                |
| debug                            | Generic ESP32            | ✅      | ✅                   |  03D                |
| debug_03C                        | Generic ESP32            | ✅      | ✅                   |  03C                |
| heltec_wifi_lora_32_V4.2         | Heltec WiFi LoRa 32 V4.2 | ❌      | ❌                   |  03C                |
| heltec_wifi_lora_32_V4.2_verbose | Heltec WiFi LoRa 32 V4.2 | ✅      | ❌                   |  03C                |
| heltec_wifi_lora_32_V4.2_debug   | Heltec WiFi LoRa 32 V4.2 | ✅      | ✅                   |  03C                |
| heltec_wifi_lora_32_V4.3         | Heltec WiFi LoRa 32 V4.3 | ❌      | ❌                   |  03C                |
| heltec_wifi_lora_32_V4.3_verbose | Heltec WiFi LoRa 32 V4.3 | ✅      | ❌                   |  03C                |
| heltec_wifi_lora_32_V4.3_debug   | Heltec WiFi LoRa 32 V4.3 | ✅      | ✅                   |  03C                |

### About display I2C address

Original displays use the address 03D. If you have a non-original display (with the address 03C), select the configuration ending in "_03C".
