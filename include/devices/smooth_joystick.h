// SmoothUI integration. Custom SmoothInput class for Joystick
// Made for C++
// Copyright (c) 2026 IgorNk500

/* WARNING!!!
 * Do not include this! Use <smooth.h> instead
 */

#ifndef _SMOOTH_JOYSTICK_H
#define _SMOOTH_JOYSTICK_H
#include <devices/pins.h>
#include <config.h>

#include <SmoothUI.h>
#include <GyverJoy.h>

// Something like `Vec2` in GLSL. Consists joystick X and Y position
// 2D Vector
struct JoystickPosition {
    int16_t x;
    int16_t y;
};

/*!
 *  @brief VRx and VRy GyverJoy joystick classes
 *  @note  Button (SW) not supported. Check `SmoothJoystick`
 */
class DoubleGyverJoy {
public:
    /*!
     *  @param    pin_vert    Vertical axis (VRy) pin
     *  @param    pin_horz    Horizontal axis (VRx) pin
     *  @param    analogReadResolution_bits analogReadResolution() for joystick
     */
    DoubleGyverJoy(pin_t pin_vert, pin_t pin_horz, 
                   uint8_t analogReadResolution_bits = CONFIG_JOYSTICK_READ_RESOLUTION) : VRx(pin_horz), VRy(pin_vert) {
        analogReadResolution(analogReadResolution_bits);
    }

    // указать пин
    /*!
     *  @brief Change joystick pins
     *   @param    pin_vert    Vertical axis (VRy) pin
     *   @param    pin_horz    Horizontal axis (VRx) pin
     */
    void setPin(pin_t pin_vert, pin_t pin_horz) {
        VRx.setPin(pin_horz);
        VRy.setPin(pin_vert);
    }

    // калибровать "ноль" с пина
    // Calibrate joystick
    void calibrate() {
        VRx.calibrate();
        VRy.calibrate();
    }

    // прочитать с пина и сделать расчёт
    // Compute position
    /// @returns X and Y position in JoystickPosition struct (2d vector)
    JoystickPosition compute() {
        return JoystickPosition(
            VRx.compute(),
            VRy.compute()
        );
    }

    // тикер, вызывать в цикле. Опрос пина по своему таймеру
    // Loop update function
    bool tick() {
        return VRx.tick() && VRy.tick();
    }

    // инвертировать (умолч. false)
    /// @brief Invert 
    /// @param ninv_x Invert on X
    /// @param ninv_y Invert on Y
    void invert(bool ninv_x, bool ninv_y) {
        VRx.invert(ninv_x);
        VRy.invert(ninv_y);
    }

    // инвертировать (умолч. false)
    /// @brief Invert on X and Y
    /// @param ninv Invert on X and Y (default false)
    void invert(bool ninv = false) { invert(ninv, ninv); }

    // установить период опроса (по умолч. 10 мс)
    /// @brief Set read period (frequency)
    /// @param nprd_x Period on X (ms)
    /// @param nprd_y Invert on Y (ms)
    void setPeriod(uint8_t nprd_x, uint8_t nprd_y) {
        VRx.setPeriod(nprd_x);
        VRy.setPeriod(nprd_y);
    }

    // установить период опроса (по умолч. 10 мс)
    /// @brief Set read period (frequency) for X and Y
    /// @param nprd Period on X and Y (ms, default 10)
    void setPeriod(uint8_t nprd = 10) { setPeriod(nprd, nprd); }

    // установить мёртвую зону
    /// @brief Set "dead zone"
    /// @param ndead_x Deadzone on X
    /// @param ndead_y Deadzone on Y
    void deadzone(uint8_t ndead_x, uint8_t ndead_y) {
        VRx.deadzone(ndead_x);
        VRy.deadzone(ndead_y);
    }

    // установить мёртвую зону
    /// @brief Set "dead zone" on X and Y
    /// @param ndead Deadzone on X and Y
    void deadzone(uint8_t ndead) { deadzone(ndead, ndead); }

    // настроить экспоненту GJ_LINEAR (умолч.), GJ_SQUARE или GJ_CUBIC
    /// @brief Set exponent
    /// @note `GJTYPE::GJ_LINEAR`, `GJTYPE::GJ_SQUARE` or `GJTYPE::GJ_CUBIC`
    /// @param nmode_x Exponent for X
    /// @param nmode_y Exponent for Y
    void exponent(GJTYPE nmode_x, GJTYPE nmode_y) {
        VRx.exponent(nmode_x);
        VRy.exponent(nmode_y);
    }

    // настроить экспоненту GJ_LINEAR (умолч.), GJ_SQUARE или GJ_CUBIC
    /// @brief Set exponent for X and Y
    /// @note `GJTYPE::GJ_LINEAR`, `GJTYPE::GJ_SQUARE` or `GJTYPE::GJ_CUBIC`
    /// @param nmode Exponent for X and Y (default GJTYPE::GJ_LINEAR)
    void exponent(GJTYPE nmode = GJTYPE::GJ_LINEAR) { exponent(nmode, nmode); }
    
    // получить значение -255.. 255
    /// @brief  Get joystick X and Y position
    /// @return JoystickPosition 2D vector with -255 <= x <= 255 and -255 <= y <= 255
    JoystickPosition value() {
        return JoystickPosition(
            VRx.value(),
            VRy.value()
        );
    }

protected:
    GyverJoy VRx;
    GyverJoy VRy;
};


/*!
 *  @brief Analog joystick support for SmoothUI
 */
class SmoothJoystick : public SmoothInput {
public:
    bool ready;
    constexpr static pin_t btn = CONFIG_PIN_JS_SEL;

    /*!
     *  @param    pin_vert    Vertical axis (VRy) pin
     *  @param    pin_horz    Horizontal axis (VRx) pin
     *  @param    pin_btn     Select button (SEL / SW) pin
     *  @param    reversed    Reversed controls
     */
    SmoothJoystick(pin_t pin_vert = CONFIG_PIN_JS_VERT, pin_t pin_horz = CONFIG_PIN_JS_HORZ, 
                   bool reversed = false
                  ) : joystick(pin_vert, pin_horz), _sw(false) { joystick.invert(reversed); }

    /// @brief Initialize pins and interrputs
    void begin() {
        // Configure pins
        pinMode(this->btn, INPUT_PULLUP);
        //analogReadResolution(12);

        // Reset button value
        this->_sw = false;

        // Configure joystick
        this->joystick.calibrate();
        this->joystick.deadzone(CONFIG_JOYSTICK_DEADZONE);
        this->joystick.exponent(GJ_CUBIC);

        // Configure instance (for joystick and button handler)
        instance() = this;

        // Attach button interrput
        attachInterrupt(digitalPinToInterrupt(this->btn), this->isr_sw, CHANGE);

        ready = true;
    }

    /// @brief Read curent state
    /// @return Smooth event (action)
    SmoothEvent read() override {
        if (!this->ready) return SmoothEvent::None;

        if (joystick.tick()) {
            JoystickPosition pos = joystick.value();

            if (pos.x != 0 || pos.y != 0) {
                if (-CONFIG_JOYSTICK_NORM_CHANGE <= pos.x <= CONFIG_JOYSTICK_NORM_CHANGE) { 
                    if (pos.y > CONFIG_JOYSTICK_NORM_CHANGE) return SmoothEvent::Next;       // DOWN
                    else if (pos.y < -CONFIG_JOYSTICK_NORM_CHANGE) return SmoothEvent::Prev; // UP
                }
                else if (-CONFIG_JOYSTICK_NORM_CHANGE <= pos.y <= CONFIG_JOYSTICK_NORM_CHANGE) {
                    if (pos.x > CONFIG_JOYSTICK_NORM_CHANGE) return SmoothEvent::Select;     // RIGHT
                    else if (pos.x < -CONFIG_JOYSTICK_NORM_CHANGE) return SmoothEvent::Back; // LEFT
                }
            }
        }

        if (this->pressed()) return SmoothEvent::Select;
        else return SmoothEvent::None;
    }

    bool pressed() const {
        if (!this->ready) return false;
        noInterrupts();
        bool sw = this->_sw;
        interrupts();

        return sw;
    }

    /// @brief Invert controls
    void invert(bool inv) { joystick.invert(inv); }

private:
    DoubleGyverJoy joystick;

    // Joystick button works via hardware interrputs (See SmoothUI/src/smoothui/Input.h; ~69 line)
    volatile bool _sw; // Button

    // Instance elevator
    static SmoothJoystick*& instance() { static SmoothJoystick* p = nullptr; return p; }

    // Interrput handler for Joystick button (SW)
//    static void SMOOTHUI_ISR IRAM_ATTR isr_sw() {
    static void SMOOTHUI_ISR isr_sw() {
        SmoothJoystick* e = instance();
        if (!e) return;

        e->_sw = !digitalRead(e->btn);
    }

};

#endif // _SMOOTH_JOYSTICK_H