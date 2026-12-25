// preloader/PreloaderConsole.cpp
// Simple logging console for devices initialization process
#include "PreloaderConsole.hpp"

#include <cstdarg>

// Reticulum Bridge namespace
namespace ReticulumBridge {

    // Preloader namespace
    namespace Preloader {

        /*!
         *  @brief Class initializer
         *   @param    dsp     Pointer to display
         *   @param  text_size Size of the text
         */
        PreloaderConsole::PreloaderConsole(Adafruit_SSD1306 *dsp, uint8_t text_size) : display(dsp), size(text_size) {
            display->setTextWrap(true); // Enable text wrapping
            display->setTextColor(SSD1306_WHITE);

            display->setCursor(0, 0);   // Reset cursor

            display->clearDisplay();
        }

        /*
        PreloaderConsole::~PreloaderConsole() {
            //this->println("Preloader work end. Deallocating old display class...");
            this->println("Preloader work end");
            //delete display; // Deallocate display, because SmoothUI has his own display class
            //display = nullptr;
        }
        */

        // Print text
        void PreloaderConsole::print(const char* text) {
            display->setTextSize(this->size);
            display->print(text);

            display->display();
        }

        // Print Arduino String
        void PreloaderConsole::print(const String& text) {
            display->setTextSize(this->size);
            display->print(text);

            display->display();
        }

        // Println text
        void PreloaderConsole::println(const char* text) {
            display->setTextSize(this->size);
            display->println(text);

            display->display();
        }

        // Print Arduino String
        void PreloaderConsole::println(const String& text) {
            display->setTextSize(this->size);
            display->println(text);

            display->display();
        }

        // Print formated text
        void PreloaderConsole::printf(const char* text, ...) {
            display->setTextSize(this->size);

            va_list args;
            va_start(args, text);
            display->vprintf(text, args);
            va_end(args);

            display->display();
        }

        // Print formated Arduino String
        void PreloaderConsole::printf(const String& text, ...) {
            display->setTextSize(this->size);

            va_list args;
            va_start(args, text);
            display->vprintf(text.c_str(), args);
            va_end(args);

            display->display();
        }
    }
}
