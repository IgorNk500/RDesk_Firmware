/* ui/settings.hpp: header for ui/settings.cpp
 * UI menu for OLED display
 *
 * SETTINGS MENU
*/
#pragma once
#include <locale.h>
#include <smooth.h>

#ifndef EXTERN
#define EXTERN extern
#endif

// Reticulum Bridge namespace
namespace ReticulumBridge {

    // Settings (ui/settings.cpp)
    class SettingsMenu : public SmoothMenu {
    public:
        /// @param title Menu title
        SettingsMenu(const char* title = MENU_SETTINGS_TITLE);
    };

    EXTERN SettingsMenu settingsMenu;
}
