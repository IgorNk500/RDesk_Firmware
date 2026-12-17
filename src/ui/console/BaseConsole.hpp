// ui/console/BaseConsole.hpp: header for ui/console/BaseConsole.cpp
// Base console class for mode debug. Based on SmoothPage
#pragma once
#include <config.h>
#include <smooth.h>

// Reticulum Bridge namespace
namespace ReticulumBridge {

    class BaseConsole : public SmoothPage {
    private:
        // Parameters from config
        static constexpr uint8_t MAX_LINES     = CONFIG_CONSOLE_MAX_LINES;
        static constexpr uint8_t LINE_LEN      = CONFIG_CONSOLE_LINE_LEN;
        static constexpr uint8_t VISIBLE_LINES = CONFIG_CONSOLE_VISIBLE_LINES;

        
        /* VOLATILE. BECAUSE PRINTING FUNCTIONS CAN BE CALLED FROM onOpenTask() (see BaseConsole.cpp) THREAD*/

        volatile char _lines[MAX_LINES][LINE_LEN];

        volatile uint8_t _head = 0;            // Line index
        volatile uint8_t _position = 0;        // Cursor position in _head
        volatile uint8_t _count = 0;           // Used buffer size (in lines)
        volatile uint8_t _scrollOffset = 0;    // Scroll offset
        volatile bool _update_required = true; // Display flip required

        void newLine();

    public:
        const char* title;
        
        BaseConsole(const char* n_title);

        // Clear the console
        void clear();

        // Print text
        void print(const char* text);

        // Print single character
        void print(char c);
        
        // Print number
        void print(int val);

        // Print Arduino String
        void print(const String& text);

        // Println text
        void println(const char* text = "");

        // Println single character
        void println(char c);

        // Println number
        void println(int val);

        // Println Arduino String
        void println(const String& text);

        // Print formated text
        void printf(const char* format, ...);

        // On animation flip
        bool tick(SmoothUI&, uint32_t dtMs) override;
        
        // Screen renderer
        // On screen update
        void draw(SmoothUI& ui, int16_t ox) override;

        // Event handler
        // On new event
        void event(SmoothUI& ui, SmoothEvent e) override;


        // On Page open
        virtual void onOpen();

        // On Page close
        virtual void onClose();

        // On Page open, but sync
        void enter(SmoothUI&) override;
    };
}