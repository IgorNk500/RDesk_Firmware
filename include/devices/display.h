// Display header
#ifndef _DISPLAY_H
#define _DISPLAY_H
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <config.h>
//#include <devices/pins.h>

#pragma region Configuration
// Display configuration
/*
 * I2C PINS ON ESP32:
 *     21(SDA), 22(SCL)
 *     (SCL is SCK)
*/

/* SEE ssd1306_128x64_i2c EXAMPLE IN PIO LIBRARIES */

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// The pins for I2C are defined by the Wire-library. 
// On an arduino UNO:       A4(SDA), A5(SCL)
// On an arduino MEGA 2560: 20(SDA), 21(SCL)
// On an arduino LEONARDO:   2(SDA),  3(SCL), ...
//#define SCREEN_WIDTH 128 // OLED display width, in pixels
//#define SCREEN_HEIGHT 64 // OLED display height, in pixels

//#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
//#define SCREEN_ADDRESS 0x3D ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32

/* =============================================== */

#define OLED_RESET CONFIG_PIN_DISPLAY_RESET

#ifdef CONFIG_DISPLAY_03C

#define SCREEN_ADDRESS 0x3C // If you use not original display
#define SMOOTHUI_I2C_ADDRESS 0x3C

#else

#define SCREEN_ADDRESS 0x3D
#define SMOOTHUI_I2C_ADDRESS 0x3D

#endif

#pragma endregion


static Adafruit_SSD1306 display(CONFIG_DISPLAY_WIDTH, CONFIG_DISPLAY_HEIGHT, &Wire, OLED_RESET,
                                CONFIG_DISPLAY_SPEED, CONFIG_DISPLAY_AFTER_SPEED
                               );

namespace DisplayFunctions {

    void push(Adafruit_GFX*, const uint16_t*, int16_t, int16_t, int16_t) {
        display.display();
    }

    inline uint8_t* get_buffer() {
        return display.getBuffer();
    }

} // namespace DisplayFunctions

#endif // _DISPLAY_H