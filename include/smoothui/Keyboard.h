// smoothui/Keyboard.h
// SmoothUI keyboard widget
// Include <smooth.h> before including this!
// Made for C++
// Copyright 2026 IgorNk500
#pragma once
#include <SmoothUI.h>

#include <locale.h>

#pragma region Keyboard

// Invert zone
static void invertRect(SmoothCanvas& gfx, int16_t x, int16_t y, int16_t w, int16_t h) {
    for (int16_t yy = y; yy < y + h; ++yy)
        for (int16_t xx = x; xx < x + w; ++xx)
            gfx.invertPixel(xx, yy);
}

class SmoothKeyboardPage : public SmoothPage {
private:
    char* _buffer;
    size_t _max_len;
    int16_t _cursor = 0;
    bool _shift = false;
    uint8_t _mode = 0;
    bool _update_required = false;

public:
    SmoothKeyboardPage(char* buffer, size_t max_len, const char* title = KEYBOARD_TITLE) : 
    SmoothPage(title), _buffer(buffer), _max_len(max_len) {}

    /// @brief Set buffer and size
    /// @param buffer Pointer to buffer
    /// @param max_len Buffer size. Use `sizeof(buffer)`
    void set(char* buffer, size_t max_len) {
        _buffer = buffer;
        _max_len = max_len;
    }
    
    // Clear the buffer
    void clear() {
        _buffer[0] = '\0';
        _max_len = 1;
    }

    // On enter
    void enter(SmoothUI&) override {
        _cursor = 0;
        _shift = false;
        _mode = 0;
        _update_required = true;
    }

    // On animation tick
    bool tick(SmoothUI&, uint32_t) override {
        /*
        if (_update_required) {
            _update_required = false;
            return true;
        }
        */
        return false;
    }

    // On rendering update
    void draw(SmoothUI& ui, int16_t ox) {
        auto& gfx = ui.gfx(); // Get Adafruit_GFX (SmoothCanvas) object
        ui.titleBar(ox, _title);

        // Coordinates
        const int16_t top = ui.titleHeight();
        const int16_t lh  = ui.lineHeight();
        const int16_t w   = ui.width();
        const int16_t h   = ui.height();

        // Text box
        int16_t fieldH = lh + 4;
        #ifdef SMOOTHUI_MONO
        gfx.drawRect(ox + 2, top, w - 4, fieldH, WHITE);
        #else
        ui.box(ox + 2, top, w - 4, fieldH, ui.theme.track);
        #endif
        char shown[64];
        size_t len = strlen(_buffer);
        size_t max_chars = (w - 8) / ui.textWidth("A");
        if (len > max_chars) {
            strncpy(shown, _buffer + (len - max_chars), max_chars);
            shown[max_chars] = '\0';
        } else {
            strncpy(shown, _buffer, sizeof(shown));
        }
        ui.textCentered(ox + w / 2, top + 2, shown, ui.theme.text);

        // Keyboard
        int16_t gridTop = top + fieldH + 2;
        int16_t gridH   = h - gridTop;
        int16_t cols    = 7;
        int16_t rows    = gridH / lh;
        if (rows < 2) rows = 2;
        if (rows > 4) rows = 4;

        const char* set = _mode == 0
            ? (_shift ? "ABCDEFGHIJKLMNOPQRSTUVWXYZ" : "abcdefghijklmnopqrstuvwxyz")
            : "0123456789 .,!?@#";
        size_t setLen = strlen(set);
        if (setLen > cols * rows) setLen = cols * rows;

        for (int16_t i = 0; i < setLen; ++i) {
            int16_t col = i % cols;
            int16_t row = i / cols;
            int16_t x   = ox + 2 + col * (w - 4) / cols;
            int16_t y   = gridTop + row * lh;

            bool sel = (i == _cursor);
            if (sel) {
                ui.box(x, y, (w - 4) / cols, lh, ui.theme.accent);
            }
            char sym[2] = { set[i], '\0' };
            ui.textCentered(x + ((w - 4) / cols) / 2, y, sym,
                            sel ? ui.theme.accentText : ui.theme.text);
        }

        // Shift/Mode help buttons
        int16_t ctrlY = gridTop + (rows - 1) * lh;
        int16_t shiftW = 22;
        int16_t modeW  = 22;

        // Shift
        bool shiftSel = (_cursor == setLen);
        if (shiftSel) {
            #ifdef SMOOTHUI_MONO
            invertRect(gfx, ox + 2, ctrlY, shiftW, lh);
            #else
            ui.box(ox + 2, ctrlY, shiftW, lh, ui.theme.accent);
            #endif
        }
        ui.textCentered(ox + 2 + shiftW / 2, ctrlY, KEYBOARD_SHIFT,
                        shiftSel ? ui.theme.accentText : ui.theme.textDim);
        // Mode
        bool modeSel = (_cursor == setLen + 1);
        if (modeSel) {
            #ifdef SMOOTHUI_MONO
            invertRect(gfx, ox + w - 2 - modeW, ctrlY, modeW, lh);
            #else
            ui.box(ox + w - 2 - modeW, ctrlY, modeW, lh, ui.theme.accent);
            #endif
        }
        ui.textCentered(ox + w - 2 - modeW / 2, ctrlY,
                        _mode == 0 ? KEYBOARD_MODE_SPECIAL: KEYBOARD_MODE_SYMBOLS,
                        modeSel ? ui.theme.accentText : ui.theme.textDim);
    }

    // On controls event
    void event(SmoothUI& ui, SmoothEvent e) override {
        const char* set = _mode == 0
            ? (_shift ? "ABCDEFGHIJKLMNOPQRSTUVWXYZ" : "abcdefghijklmnopqrstuvwxyz")
            : "0123456789 .,!?@#";

        int16_t rows = (ui.height() - ui.titleHeight() - (ui.lineHeight() + 8)) / ui.lineHeight();
        if (rows < 2) rows = 2;
        int16_t total = strlen(set);
        int16_t ctrlShift = total;
        int16_t ctrlMode  = total + 1;

        switch (e) {
            case SmoothEvent::Next: {
                _cursor = (_cursor + 1) % (total + 2);
                ui.redraw();

                break;
            }

            case SmoothEvent::Prev: {
                _cursor = (_cursor + total + 1) % (total + 2);
                ui.redraw();

                break;
            }

            case SmoothEvent::Select: {
                if (_cursor == ctrlShift) {
                    _shift = !_shift;
                } else if (_cursor == ctrlMode) {
                    _mode = 1 - _mode;
                } else if (_cursor < total) {
                    size_t len = strlen(_buffer);
                    if (len + 1 < _max_len) {
                        _buffer[len] = set[_cursor];
                        _buffer[len + 1] = '\0';
                    }
                }
                ui.redraw();

                break;
            }
            case SmoothEvent::Back: {
                if (strlen(_buffer) > 0) {
                    _buffer[strlen(_buffer) - 1] = '\0';
                    ui.redraw();
                } else {
                    ui.back();
                }

                break;
            }
        }
    }
};

#pragma endregion


#pragma region Menu with keyboard



#pragma endregion