/* ui/settings.cpp
 * UI menu for OLED display
 *
 * SETTINGS MENU
*/
#include "settings.hpp"

#include <copyright.h>
#include <version_overwrite.h>
#include <ui_specials.h>

// Reticulum Bridge namespace
namespace ReticulumBridge {

    // Settings (ui/settings.cpp)
    /// @param title Menu title
    SettingsMenu::SettingsMenu(const char* title) : SmoothMenu(title) {
        // Initialize components
#pragma region MENU
 
        #ifdef MENU_SHARED_NAME
        addInfo(MENU_SHARED_NAME, versionize(VERSION));
        #endif

        #ifdef MENU_SHARED_COPYRIGHT
        addInfo(MENU_SHARED_COPYRIGHT, "");
        #endif

#pragma endregion

    }

    SettingsMenu settingsMenu = {};
}
