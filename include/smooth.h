// SmoothUI config
// Made for C++
// Copyright (c) 2026 IgorNk500
#ifndef _SMOOTH_H
#define _SMOOTH_H

// SmoothUI configuration
//#define SMOOTHUI_SSD1306_128X64
#define SMOOTHUI_CUSTOM_DISPLAY
#define SMOOTHUI_MONO 1

#include <SmoothUI.h>

#ifdef CONFIG_CONTROLS_JOYSTICK

// Joystick class
#include <devices/smooth_joystick.h>

#endif // CONFIG_CONTROLS_JOYSTICK

#endif // _SMOOTH_H
