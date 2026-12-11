// This UI engine (can be faster than SmoothUI) not using yet

// UI engine for Adafruit GFX + Adafruit SSD1306
// Made for C++
// Copyright (c) 2026 IgorNk500
#ifndef _DISPLAY_UI_H
#define _DISPLAY_UI_H
#include <Arduino.h>
#include <cstdint>
#include <devices/display.h>


/*
 * !!!!!! PLEASE READ IT BEFORE USING !!!!!!!
 * !!! Begin display via display.begin()  !!!
 * !!! before rendering any element or ui !!!
 * !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
 * 
 * You can show element(s) via element.show() (for one element, render + show)
 *                                                or
 *                         via display.display() before rendering all elements (for multiple elements)
 */


namespace UI {
    using one_pos_t = int16_t; // Max position is 128, but position can be negative

    /*! 
     *  @brief Position type
     *  @note like Vec2
     */
    struct Position {
        one_pos_t x;
        one_pos_t y;

        // OPERATORS //
        constexpr pos_t operator-(const pos_t other) {
            return pos_t(
                this->x - other.x,
                this->y - other.y
            );
        }
        constexpr pos_t operator-=(const pos_t other) { *this = *this - other; return *this; }
        
        constexpr pos_t operator+(const pos_t other) {
            return pos_t(
                this->x + other.x,
                this->y + other.y
            );
        }
        constexpr pos_t operator+=(const pos_t other) { *this = *this + other; return *this; }

        constexpr bool operator==(const pos_t other) {
            return (this->x == other.x) && (this->y == other.y);
        }

        constexpr bool operator!=(const pos_t other) {
            return (this->x != other.x) || (this->y != other.y);
        }
        ///////////////
    };
    using pos_t = Position;

#pragma region Base element classes

    /*! 
     *  @brief Base UI element
     *  @note  Virtual class, use children or create your own
     */
    class Element {
    public:
        pos_t pos;
        bool color; // White or black

        /*!
         *  @param    x     Absolute X position (`unsigned`, `int8`)
         *  @param    y     Absolute Y position (`unsigned`, `int8`)
         *  @param    color Color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         */
        constexpr Element(one_pos_t x, one_pos_t y, bool color = SSD1306_WHITE) : pos(pos_t(x, y)), color(color) {}

        /*!
         *  @param    add    position modififer; used in combinated elements
         */
        virtual void render(const pos_t add = pos_t(0, 0)) const {}; // Render function

        /*!
         *  @brief Render & show the element
         *  @param    add    position modififer; used in combinated elements
         */
        void show(const pos_t add = pos_t(0, 0)) const {
            this->render(add);
            display.display();
        }

        // Invert the element color
        constexpr void invert() {
            this->color = !this->color;
        }
    };

    /*! 
     *  @brief Simple not-filled box 
     */
    class BoxElement : public Element {
    public:
        pos_t end_pos;
        uint8_t size;

        /*!
         *  @param    x0    Absolute X position (`unsigned`, `int8`)
         *  @param    y0    Absolute Y position (`unsigned`, `int8`)
         *  @param    x1    Relative X size (width)
         *  @param    y1    Relative Y size (height)
         *  @param    size  Border size, in pixels
         *  @param    color Color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         */
        constexpr BoxElement(one_pos_t x0, one_pos_t y0, one_pos_t x1, one_pos_t y1,
                             uint8_t size = 1, bool color = SSD1306_WHITE
                            ) : Element(x0, y0, color), end_pos(pos_t(x1, y1) + pos_t(x0, y0)), size(size) {}

        /*!
         *  @param    add    position modififer; used in combinated elements
         */
        void render(const pos_t add = pos_t(0, 0)) const {
            pos_t final_pos = (pos_t)(this->pos) + (pos_t)(add);
            pos_t final_end_pos = (pos_t)(this->end_pos) + (pos_t)(add);

            for (uint8_t i = 0; i < this->size; i++) {
                display.drawRect(
                    final_pos.x + i, final_pos.y + i,
                    final_end_pos.x + i, final_end_pos.y + i,
                    this->color
                );
            }
        }
    };

    /*! 
     *  @brief BoxElement with filling
     */
    class FilledBoxElement : public BoxElement {
    public:
        bool fill_color;

        /*!
         *  @param    x0         Absolute X position (`unsigned`, `int8`)
         *  @param    y0         Absolute Y position (`unsigned`, `int8`)
         *  @param    x1         Relative X size (width)
         *  @param    y1         Relative Y size (height)
         *  @param    size       Border size, in pixels
         *  @param    color      Color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         *  @param    fill_color Inner fill color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         */
        constexpr FilledBoxElement(one_pos_t x0, one_pos_t y0, one_pos_t x1, one_pos_t y1,
                                   uint8_t size = 1, bool color = SSD1306_WHITE, bool fill_color = SSD1306_WHITE
                                  ) : BoxElement(x0, y0, x1, y1, size, color), fill_color(fill_color) {}
        
        /*!
         *  @param    add    position modififer; used in combinated elements
         */
        void render(const pos_t add = pos_t(0, 0)) const {
            // Draw filled box
            display.fillRect(
                this->pos.x + add.x, this->pos.y + add.y,
                this->end_pos.x + add.x, this->end_pos.y + add.y,
                this->fill_color
            );

            // Draw border
            BoxElement::render(add);
        }
    };

    /*! 
     *  @brief BoxElement with rounded corners
     */
    class RoundBoxElement : public BoxElement {
    public:
        unsigned int radius;

        /*!
         *  @param    x0     Absolute X position (`unsigned`, `int8`)
         *  @param    y0     Absolute Y position (`unsigned`, `int8`)
         *  @param    x1     Relative X size (width)
         *  @param    y1     Relative Y size (height)
         *  @param    radius Corners round radius
         *  @param    size   Border size, in pixels
         *  @param    color  Color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         */
        constexpr RoundBoxElement(one_pos_t x0, one_pos_t y0, one_pos_t x1, one_pos_t y1,
                                  unsigned int radius, uint8_t size = 1, bool color = SSD1306_WHITE
                                 ) : BoxElement(x0, y0, x1, y1, size, color), radius(radius) {}
        
        /*!
         *  @param    add    position modififer; used in combinated elements
         */
        void render(const pos_t add = pos_t(0, 0)) const {
            pos_t final_pos = (pos_t)(this->pos) + (pos_t)(add);
            pos_t final_end_pos = (pos_t)(this->end_pos) + (pos_t)(add);

            for (uint8_t i = 0; i < this->size; i++) {
                display.drawRoundRect(
                    final_pos.x + i, final_pos.y + i,
                    final_end_pos.x + i, final_end_pos.y + i,
                    this->radius, this->color
                );
            }
        }
    };

     /*! 
     *  @brief FilledBoxElement with rounded corners
     */
    class FilledRoundBoxElement : public RoundBoxElement {
    public:
        bool fill_color;

        /*!
         *  @param    x0         Absolute X position (`unsigned`, `int8`)
         *  @param    y0         Absolute Y position (`unsigned`, `int8`)
         *  @param    x1         Relative X size (width)
         *  @param    y1         Relative Y size (height)
         *  @param    radius     Corners round radius
         *  @param    size       Border size, in pixels
         *  @param    fill_color Inner color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         *  @param    color      Color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         */
        constexpr FilledRoundBoxElement(one_pos_t x0, one_pos_t y0, one_pos_t x1, one_pos_t y1,
                                        unsigned int radius, uint8_t size = 1,
                                        bool fill_color = SSD1306_WHITE, bool color = SSD1306_WHITE
                                       ) : RoundBoxElement(x0, y0, x1, y1, radius, size, color), fill_color(fill_color) {}
        
        /*!
         *  @param    add    position modififer; used in combinated elements
         */
        void render(const pos_t add = pos_t(0, 0)) const {
            // Draw filled box
            display.fillRoundRect(
                this->pos.x + add.x, this->pos.y + add.y,
                this->end_pos.x + add.x, this->end_pos.y + add.y,
                this->radius, this->fill_color
            );

            // Draw border
            RoundBoxElement::render(add);
        }
    };

    /*! 
     *  @brief Simple text
     */
    class TextElement : public Element {
    public:
        String text;
        uint8_t text_size;

        /*!
         *  @param    text  Text in the element
         *  @param    x     Absolute X position (`unsigned`, `int8`)
         *  @param    y     Absolute Y position (`unsigned`, `int8`)
         *  @param    color Color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         */
        TextElement(const String text, uint8_t size, 
                    one_pos_t x = 0, one_pos_t y = 0, bool color = SSD1306_WHITE
                   ) : Element(x, y, color), text(text) {}

        /*!
         *  @param    add    position modififer; used in combinated elements
         */
        void render(const pos_t add = pos_t(0, 0)) const {
            display.setTextSize(this->text_size);
            display.setTextColor(this->color);
            display.setCursor(this->pos.x + add.x, this->pos.y + add.y);

            display.println(this->text);
        }
    };

    using bitmap_t = unsigned char[]; // Bitmap array type
    /*! 
     *  @brief Simple bitmap image element
     *  @note  Unset bits in bitmap are transpanent
     */
    class ImageElement : public Element {
    public:
        pos_t end_pos;
        const bitmap_t *bitmap;

        /*!
         *  @param    bitmap Pointer to PROGMEM byte array with monochrome bitmap
         *  @param    x0     Absolute X position (`unsigned`, `int8`)
         *  @param    y0     Absolute Y position (`unsigned`, `int8`)
         *  @param    x1     Relative X size (width)
         *  @param    y1     Relative Y size (height)
         *  @param    color  Foreground color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         */
        ImageElement(const bitmap_t *bitmap, one_pos_t x0, one_pos_t y0, one_pos_t x1, one_pos_t y1,
                     bool color
                    ) : Element(x0, y0, color), end_pos(pos_t(x1, y1)), bitmap(bitmap) {}

        /*!
         *  @param    add    position modififer; used in combinated elements
         */
        void render(const pos_t add = pos_t(0, 0)) const {
            display.drawBitmap(
                this->pos.x + add.x, this->pos.y + add.y,
                *this->bitmap,
                this->end_pos.x + add.x, this->end_pos.y + add.y,
                this->color
            );
        }
    };

#pragma endregion // Base element classes


#pragma region Combinated element classes

    /*!
     *  @brief Combinated elements base class
     *  @note  + Combinated element is an element that is made up of other elements
     *  @note  + Virtual class, use children or create your own
     */
    class CombinatedElement : public Element {
    public:
        using Element::Element;
    };


    /*! 
     *  @brief Simple box with text. Only left+regiht (x) and up+down (y) padding supported.
     *  @note  This is combination: BoxElement + TextElement
     */
    class TextBoxElement : public CombinatedElement {
    public:
        pos_t padding;

        /*!
         *  @param    text        TextElement text
         *  @param    x0          Absolute X position (`unsigned`, `int8`)
         *  @param    y0          Absolute Y position (`unsigned`, `int8`)
         *  @param    padding_x   Box padding over text size (left+right)
         *  @param    padding_y   Box padding over text size (up+down)
         *  @param    text_size   TextElement text size
         *  @param    border_size BoxElement border size, in pixels
         *  @param    color       Color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         * 
         *  @note     Padding is taken into account from the outer side of the box
         */
        TextBoxElement(const String text, one_pos_t x, one_pos_t y, uint8_t padding_x, uint8_t padding_y,
                       uint8_t text_size, uint8_t border_size = 1, bool color = SSD1306_WHITE
                      ) : CombinatedElement(x, y, color), padding(padding_x, padding_y),
                          box(0, 0, padding_x * 2, padding_y * 2, border_size, color),
                          text(text, text_size, padding_x, padding_y, color) { this->_resize_box(); }
        
        // Set new text and update box size
        void set_text(String text) {
            if (this->text.text != text) {
                this->text.text = text;
                this->_resize_box();
            }
        }

        /*!
         *  @param    add    position modififer; used in combinated elements
         */
        void render(const pos_t add = pos_t(0, 0)) const {
            // Render all elements
            this->text.render(pos_t(this->pos) + pos_t(add));
            this->box.render(pos_t(this->pos) + pos_t(add));
        }

        constexpr void invert() {
            Element::invert();
            box.color = this->color;
            text.color = this->color;
        }

    protected: // Elements of the combination are protected
        BoxElement box;
        TextElement text;

    private:
        // Compute box size
        void _resize_box() {
            int16_t x, y;
            uint16_t w, h;

            display.setTextSize(this->text.text_size);
            display.getTextBounds(this->text.text, this->padding.x, this->padding.y, &x, &y, &w, &h); // Get text size

            this->box.pos.x = x - this->padding.x;
            this->box.pos.y = y - this->padding.y;

            this->box.end_pos.x = w + this->padding.x;
            this->box.end_pos.y = h + this->padding.y;
        }
    };
    
    /*! 
     *  @brief Filled TextBoxElement. Only left+regiht (x) and up+down (y) padding supported.
     *  @note  This is combination: BoxElement + TextElement (inherited from TextBoxElement)
     */
    class FilledTextBoxElement : public TextBoxElement {
    public:
        bool fill_color;

        /*!
         *  @param    text        TextElement text
         *  @param    x0          Absolute X position (`unsigned`, `int8`)
         *  @param    y0          Absolute Y position (`unsigned`, `int8`)
         *  @param    padding_x   Box padding over text size (left+right)
         *  @param    padding_y   Box padding over text size (up+down)
         *  @param    text_size   TextElement text size
         *  @param    border_size BoxElement border size, in pixels
         *  @param    fill_color  Inner color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         *  @param    color       Color (white or black) in bool type, where `true` is WHITE and `false` is BLACK
         * 
         *  @note     Padding is taken into account from the outer side of the box
         */
        FilledTextBoxElement(const String text, one_pos_t x, one_pos_t y, uint8_t padding_x, uint8_t padding_y,
                             uint8_t text_size, uint8_t border_size = 1,
                             bool fill_color = SSD1306_WHITE, bool color = SSD1306_WHITE
                            ) : TextBoxElement(text, x, y, padding_x, padding_y, text_size, border_size, color),
                                fill_color(fill_color) {}
        
        /*!
         *  @param    add    position modififer; used in combinated elements
         */
        void render(const pos_t add = pos_t(0, 0)) const {
            // Fill the area
            display.fillRect(
                pos.x + add.x, pos.y + add.y,
                this->box.end_pos.x + add.x, this->box.end_pos.y + add.y,
                this->fill_color
            );

            // Render TextBoxElement
            TextBoxElement::render(add);
        }
    };

#pragma endregion // Combinated element classes


#pragma region Interactive element classes

    /*! 
     *  @brief Classic Adafruit Button, modified for better compatibility
     *  @note  Based on Adafruit_GFX_Button
    */
    class ClassicButtonElement : public Adafruit_GFX_Button {
    public:
        /*!
         *  @param    x0         The X coordinate of the Upper-Left corner of the button
         *  @param    y0         The Y coordinate of the Upper-Left corner of the button
         *  @param    x1         Width of the buttton
         *  @param    y1         Height of the buttton
         *  @param    outline    Color of the outline (`bool`; `true` - WHITE `false` - BLACK)
         *  @param    fill       Color of the button fill (`bool`; `true` - WHITE `false` - BLACK)
         *  @param    textcolor  Color of the button label (`bool`; `true` - WHITE `false` - BLACK)
         *  @param    label      Ascii string of the text inside the button
         *  @param    textsize_x The font magnification in X-axis of the label text
         *  @param    textsize_y The font magnification in Y-axis of the label text
         * 
         *  @note This constructor calls Adafruit_GFX_Button::initButtonUL()
         */
        ClassicButtonElement(one_pos_t x0, one_pos_t y0, one_pos_t x1, one_pos_t y1,
                            String label, uint8_t textsize_x, uint8_t textsize_y,
                            bool outline = SSD1306_WHITE, bool fill = SSD1306_BLACK, bool textcolor = SSD1306_WHITE
                            ) : Adafruit_GFX_Button() {
                                this->initButtonUL(&display, x0, y0, x1, y1, outline, fill, textcolor,
                                                (char*)(label.c_str()), textsize_x, textsize_y
                                                );
                            }
        
        /*!
         *  @param    x0         The X coordinate of the Upper-Left corner of the button
         *  @param    y0         The Y coordinate of the Upper-Left corner of the button
         *  @param    x1         Width of the buttton
         *  @param    y1         Height of the buttton
         *  @param    outline    Color of the outline (`bool`; `true` - WHITE `false` - BLACK)
         *  @param    fill       Color of the button fill (`bool`; `true` - WHITE `false` - BLACK)
         *  @param    textcolor  Color of the button label (`bool`; `true` - WHITE `false` - BLACK)
         *  @param    label      Ascii string of the text inside the button
         *  @param    textsize   The font magnification of the label text
         * 
         *  @note This constructor calls Adafruit_GFX_Button::initButtonUL()
         */
        ClassicButtonElement(one_pos_t x0, one_pos_t y0, one_pos_t x1, one_pos_t y1,
                            String label, uint8_t textsize,
                            bool outline = SSD1306_WHITE, bool fill = SSD1306_BLACK, bool textcolor = SSD1306_WHITE
                            ) : ClassicButtonElement(x0, y0, x1, y1, label, textsize, textsize, outline, fill, textcolor) {}
        
        // Compatible rendering function
        void render() {
            if (this->isPressed()) {
                this->drawButton(true); // Draw inverted
            } else this->drawButton(false);
        }
    };

    /*! 
     *  @brief Classic Adafruit Button (ClassicButtonElement), but selector (enabled / disabled; checker)
     *  @note  Based on ClassicButtonElement, that based on Adafruit_GFX_Button
     */
    class ClassicSelectableButtonElement : public ClassicButtonElement {
    public:
        bool checked = false;

        using ClassicButtonElement::ClassicButtonElement;

        void render() {
            if (this->justPressed()) {
                this->checked = !this->checked;
            }

            this->drawButton(this->checked);
        }
    };

    /*! 
     *  @brief Button, based on TextBoxElement
     *  @note  `color` var is dynamic
     */
    class ButtonElement : public TextBoxElement {
    public:
        bool enabled = true; // Can be pressed
        bool pressed = false;

        using TextBoxElement::TextBoxElement;

        constexpr void press(bool state = true) {
            if (this->pressed != state) invert();

            if (state && this->enabled) {
                this->pressed = true;
            } else if (!state) {
                this->pressed = false;
            }
        }

        // Toggle button state
        constexpr void toggle() {
            press(!this->pressed);
        }
    };

#pragma endregion // Interactive element classes


///////////////


#pragma region UI classes

#pragma endregion // UI classes


#pragma region Menu classes

#pragma endregion // Menu classes

} // namespace UI

#endif // _DISPLAY_UI_H
