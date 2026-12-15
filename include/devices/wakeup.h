// devices/wakeup.h
// Wakeup from Deep Sleep config
#ifndef _DEVICES_RTC_H
#define _DEVICES_RTC_H
#include <Arduino.h>

#if defined(HELTEC_WIFI_LORA_32_V4) || defined(HELTEC_WIFI_LORA_32_V3)

#define PIN_WAKEUP GPIO_NUM_0 // USER/PRG button

#else

#include <config.h>

#ifdef CONFIG_CONTROLS_ENCODER
#define PIN_WAKEUP CONFIG_PIN_ENCODER_SW
#elifdef CONFIG_CONTROLS_JOYSTICK
#define PIN_WAKEUP CONFIG_PIN_JS_SEL
#elifdef CONFIG_CONTROLS_BUTTONS
#define PIN_WAKEUP CONFIG_PIN_BUTTONS_OK
#endif // CONFIG_CONTROLS_ENCODER

#endif // defined(HELTEC_WIFI_LORA_32_V4) || defined(HELTEC_WIFI_LORA_32_V3)

#endif // _DEVICES_RTC_H