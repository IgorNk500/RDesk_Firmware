// preloader/PreloaderConsole.hpp: header for preloader/PreloaderConsole.cpp
// Simple logging console for devices initialization process
#ifndef _PRELOADER_CONSOLE_HPP
#define _PRELOADER_CONSOLE_HPP
#include <Adafruit_SSD1306.h>

#include <config.h>

// Reticulum Bridge namespace
namespace ReticulumBridge {

// Preloader namespace
namespace Preloader {

        /// @brief Simple console for preloader
        class PreloaderConsole {
        public:
            Adafruit_SSD1306 *display;  // Display pointer
            const uint8_t size; // Text size

            /*!
             *  @brief Class initializer
             *   @param    dsp     Pointer to display
             *   @param  text_size Size of the text
             */
            PreloaderConsole(Adafruit_SSD1306 *dsp, uint8_t text_size = CONFIG_PRELOADER_CONSOLE_TEXT_SIZE);

            ~PreloaderConsole();

            // Print text
            void print(const char* text);

            // Print Arduino String
            void print(const String& text);

            // Println text
            void println(const char* text);

            // Print Arduino String
            void println(const String& text);

            // Print formated text
            void printf(const char* text, ...);

            // Print formated Arduino String
            void printf(const String& text, ...);

        };
    }
}


#endif // _PRELOADER_CONSOLE_HPP