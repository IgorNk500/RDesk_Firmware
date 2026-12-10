/* ui/settings.hpp: header for ui/settings.cpp
 * UI menu for OLED display
 *
 * SETTINGS MENU
*/
#ifndef _SETTINGS_MENU_HPP
#define _SETTINGS_MENU_HPP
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

#endif // _SETTINGS_MENU_HPP