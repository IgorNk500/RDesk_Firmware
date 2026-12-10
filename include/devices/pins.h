// Default pins for ReticulumBridge
#ifndef _PINS_H
#define _PINS_H
#include <cstdint>
//typedef pin_t;

// Default PIN type
typedef uint8_t pin_t;

#pragma region Display

#define DISPLAY_SCK 22
#define DISPLAY_SDA 21

#pragma endregion

#ifndef BUTTONS
#pragma region Controls (Joystick)

#define JS_VERT 34 // VRy
#define JS_HORZ 35 // VRx
#define JS_SEL 32  // Select (SW)

#pragma endregion

#else // BUTTONS
#pragma region Controls (Buttons)
#error "Buttons control is not ready yet"
#pragma endregion
#endif // BUTTONS

#pragma region LoRa module (E32 or native SX1276)
#ifndef SX1276

#define LORA_TXD 16 // Serial2 RX pin
#define LORA_RXD 17 // Serial2 TX pin
#define LORA_AUX 5  // SLEEP mode pin
#define LORA_M0  18 // READY mode 0 pin
#define LORA_M1  19 // READY mode 1 pin

#else // SX1276
#error "SX1276 is not ready yet"
#endif // SX1276
#pragma endregion


//#ifndef LED_BUILTIN
//#define LED_BUILTIN 2   // the blue LED on most ESP32 boards
//#endif

#endif // _PINS_H