/* !!! AUTO GENERATED CONFIG !!! */
#ifndef _RB_CONFIG_H
#define _RB_CONFIG_H

///// SERIAL DEBUG /////
#define SERIAL_SPEED 115200 // Boud

///// PRELOADER /////
#define PRELOADER_CONSOLE_TEXT_SIZE 2

///// CONTROLS /////
//#define BUTTONS

///// DISPLAY /////
#define DISPLAY_03C

#define DISPLAY_SPEED  800000 // Display speed; in Hz
#define DISPLAY_SPLASH 2000   // Display splash time in ms. Set 0 for disable the splash

///// CONSOLE /////
#define CONSOLE_MAX_LINES             32 // Max lines in memory
#define CONSOLE_LINE_LEN              22 // Max line length + '\0'
#define CONSOLE_VISIBLE_LINES         6  // For 64px (without SmoothPage title)
#define CONSOLE_FORMATTED_BUFFER_SIZE 128

///// SmoothJoystick /////
#define JOYSTICK_READ_RESOLUTION 12 // analogReadResolution() for joystick
#define JOYSTICK_DEADZONE        30 // "Dead zone"
#define JOYSTICK_NORM_CHANGE     25 // Joystick normal (no action) change

///// LoRa /////
#define EBYTE_E32_BOD           9600       // Serial speed
#define EBYTE_E32_SERIAL_MODE   SERIAL_8N1 // Serial mode
#define EBYTE_E32_PREREAD_PAUSE 10         // ms; pause before data read; recommended 10
#define EBYTE_E32_STAB_PAUSE    2          // ms; wait_for_ready() stabilization pause; recommended 2

///// RNODE /////
// KISS protocol //
#define KISS_BUFFER_SIZE 512 // 512 - max size

// RNode protocol //
// Device metadata
#ifndef BOARD
#define BOARD 0x35 // Generic ESP32
#endif

#ifndef PLATFORM
#define PLATFORM 0x80 // ESP32
#endif

#ifndef DEVICE_MCU
#define DEVICE_MCU 0x00 // ESP32
#endif

#ifndef RNODE_VERSION
#define RNODE_VERSION {0x01, 0x4B} // [major, minor]; 1.75 (CE)
#endif

// BLE Name //
#define RNODE_BLE_NAME "RNode RDesk" // Must start with "RNode"

#endif // _RB_CONFIG_H
