// ui/console/BaseConsole.cpp
// Base console class for mode debug. Based on SmoothPage
#include "BaseConsole.hpp"
#include <ui_specials.h>
#include <locale.h>

#include <stdarg.h>

#include <FreeRTOS.h>

// Async task for enter()
static void onOpenTask(void *pvParameters) {
    ReticulumBridge::BaseConsole *pThis = (ReticulumBridge::BaseConsole *)pvParameters;
    pThis->onOpen();
}

// Async task for page close (SmoothEvent::Back) in event()
static void onCloseTask(void *pvParameters) {
    ReticulumBridge::BaseConsole *pThis = (ReticulumBridge::BaseConsole *)pvParameters;
    pThis->onClose();
}

// Reticulum Bridge namespace
namespace ReticulumBridge {

    void BaseConsole::newLine() {
        xSemaphoreTake(_mux, portMAX_DELAY);

        _head = (_head + 1) % MAX_LINES;
        _position = 0;
        _lines[_head][0] = '\0'; // Clear the line

        if (_count < MAX_LINES) {
            _count++;
        }

        // autoscroll
        if (_scrollOffset > 0 && _scrollOffset < _count - VISIBLE_LINES) {
            _scrollOffset++;
        } else {
            _scrollOffset = 0;
        }

        xSemaphoreGive(_mux);
    }

    BaseConsole::BaseConsole(const char* n_title) : title(n_title) { clear(); }

    // Clear the console
    void BaseConsole::clear() {
        xSemaphoreTake(_mux, portMAX_DELAY);

        _head = 0;
        _position = 0;
        _count = 0;
        _scrollOffset = 0;
        _lines[0][0] = '\0';

        _update_required = true;

        xSemaphoreGive(_mux);
    }

    // Print text
    void BaseConsole::print(const char* text) {
        if (!text) return;

        // Synchronize with Serial
        Serial.print(text);

        xSemaphoreTake(_mux, portMAX_DELAY);

        for (size_t i = 0; text[i] != '\0'; i++) {
            char c = text[i];

            if (c == '\r') {
                _position = 0; // Reset position
                continue;
            };

            if (c == '\n') {
                newLine();
                continue;
            }

            if (_position >= LINE_LEN - 1) {
                newLine();
            }

            _lines[_head][_position++] = c;
            _lines[_head][_position] = '\0';
        }

        _update_required = true;

        xSemaphoreGive(_mux);
    }

    // Print single character
    void BaseConsole::print(char c) {
        char buf[2] = { c, '\0' };
        print(buf);
    }

    // Print number
    void BaseConsole::print(int val) {
        char buf[12];
        itoa(val, buf, 10);
        print(buf);
    }

    // Print Arduino String
    void BaseConsole::print(const String& text) {
        print(text.c_str());
    }

    // Println text
    void BaseConsole::println(const char* text) {
        print(text);
        print('\n');
    }

    // Println single character
    void BaseConsole::println(char c) {
        print(c);
        print('\n');
    }

    // Println number
    void BaseConsole::println(int val) {
        print(val);
        print('\n');
    }

    // Println Arduino String
    void BaseConsole::println(const String& text) {
        print(text.c_str());
        print('\n');
    }

    // Print formated
    void BaseConsole::printf(const char* format, ...) {
        char buf[CONFIG_CONSOLE_FORMATTED_BUFFER_SIZE];
        va_list args;
        va_start(args, format);
        vsnprintf(buf, sizeof(buf), format, args);
        va_end(args);
        print(buf);
    }

    // On animation flip
    bool BaseConsole::tick(SmoothUI&, uint32_t dtMs) {
        if (!xSemaphoreTake(_mux, 0)) return;

        if (_update_required) {
            _update_required = false;
            xSemaphoreGive(_mux);
            return true;
        }

        xSemaphoreGive(_mux);
        return false;
    }

    // Screen renderer
    // On screen update
    void BaseConsole::draw(SmoothUI& ui, int16_t ox) {
        auto& gfx = ui.gfx(); // Get Adafruit_GFX (SmoothCanvas) object
        ui.titleBar(ox, _title);

        gfx.setTextSize(1);
        gfx.setTextColor(1);

        // Print title
        gfx.setCursor(2 + ox, 1);
        gfx.print(this->title);

        if (!xSemaphoreTake(_mux, 0)) return;

        // Print scroll offset
        gfx.setCursor(86 + ox, 1);
        if (_scrollOffset == 0) {
            gfx.print(console_info(CONSOLE_AUTOSCROLL));
        } else {
            gfx.printf(console_info("-%d"), _scrollOffset);
        }
        gfx.drawFastHLine(0 + ox, 10, 128, 1);

        uint8_t linesToDraw = (_count < VISIBLE_LINES) ? _count : VISIBLE_LINES;
        int16_t startIdx = (int16_t)_head - (int16_t)(linesToDraw - 1) - (int16_t)_scrollOffset;
        while (startIdx < 0) startIdx += MAX_LINES;

        for (uint8_t i = 0; i < linesToDraw; i++) {
            uint8_t idx = (startIdx + i) % MAX_LINES;
            gfx.setCursor(2 + ox, 13 + i * 8);
            gfx.print((char)_lines[idx]);
        }

        if (_count > VISIBLE_LINES) {
            uint8_t barAreaH = 50;
            uint8_t barH = (barAreaH * VISIBLE_LINES) / _count;
        if (barH < 4) barH = 4;
            uint8_t maxScroll = _count - VISIBLE_LINES;
            uint8_t barY = 13 + ((barAreaH - barH) * (maxScroll - _scrollOffset)) / maxScroll;
            gfx.fillRect(125 + ox, barY, 2, barH, 1);
        }

        xSemaphoreGive(_mux);
    }

    // Event handler
    // On new event
    void BaseConsole::event(SmoothUI& ui, SmoothEvent e) {
        if (!xSemaphoreTake(_mux, 0)) return;

        uint8_t maxScroll = (_count > VISIBLE_LINES) ? (_count - VISIBLE_LINES) : 0;

        switch (e) {
            case SmoothEvent::Prev: {
                if (_scrollOffset < maxScroll) {
                    _scrollOffset++;
                    _update_required = true;
                    ui.redraw();
                }
                break;
            }

            case SmoothEvent::Next: {
                if (_scrollOffset > 0) {
                    _scrollOffset--;
                    _update_required = true;
                    ui.redraw();
                }
                break;
            }

            case SmoothEvent::Select: {
                _scrollOffset = 0;
                _update_required = true;
                ui.redraw();

                break;
            }

            case SmoothEvent::Back: {
                // Close the page
                this->exit();

                // Reset variables and buffer
                this->clear();

                ui.back();

                break;
            }
        }

        xSemaphoreGive(_mux);
    }

    void BaseConsole::onOpen() {}
    void BaseConsole::onClose() {}

    // Run onOpen() in thread
    void BaseConsole::enter(SmoothUI&) {
        xTaskCreatePinnedToCore(
            onOpenTask, // Task function
            "",         // Debug name. For what now?
            4096,       // Stack size in BYTES
            this,       // Parameters
            1,          // Priority
            NULL,       // Handle
            1           // Run on second core
        );
    }

    // Run onClose() in thread
    void BaseConsole::exit() {
        xTaskCreatePinnedToCore(
            onCloseTask, // Task function
            "",         // Debug name. For what now?
            4096,       // Stack size in BYTES
            this,       // Parameters
            1,          // Priority
            NULL,       // Handle
            1           // Run on second core
        );
    }
}
