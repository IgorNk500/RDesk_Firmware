/* ui/main.cpp
 * UI menu for OLED display
 *
 * MAIN MENU
*/
#include "main.hpp"

#include <copyright.h>
#include <version_overwrite.h>
#include <ui_specials.h>
#include <devices/vext.h>

#include <esp_sleep.h>

#include "bridge.hpp"
#include "rnode.hpp"
#include "settings.hpp"

EXTERN SmoothUI ui; // Extern from main.cpp

// Reticulum Bridge namespace
namespace ReticulumBridge {

    // Main Menu (ui/main.cpp)
    /// @param title Menu title
    MainMenu::MainMenu(const char* title) : SmoothMenu(title) {
        // Initialize components
#pragma region MENU

        addMenu(ui_menubutton(MENU_MAIN_BRIDGE), &ReticulumBridge::bridgeMenu);
        addMenu(ui_menubutton(MENU_MAIN_RNODE), &ReticulumBridge::rnodeMenu);
        addMenu(ui_menubutton(MENU_MAIN_SETTINGS), &ReticulumBridge::settingsMenu);
        addAction(MENU_MAIN_SHUTDOWN, this->button_shutdown);

        #ifdef MENU_SHARED_NAME
        addInfo(MENU_SHARED_NAME, versionize(VERSION));
        #endif

        #ifdef MENU_SHARED_COPYRIGHT
        addInfo(MENU_SHARED_COPYRIGHT, "");
        #endif

#pragma endregion

    }

    void MainMenu::button_shutdown() {
        ui.confirm(MENU_MAIN_SHUTDOWN_CONFIRM_TEXT, MENU_MAIN_SHUTDOWN_CONFIRM_SUBTEXT, button_shutdown_confirm,
                   MENU_SHARED_YES, MENU_SHARED_NO, true);
    }

    void MainMenu::button_shutdown_confirm(bool yes) {
        if (yes) {
            ui.alert(MENU_MAIN_SHUTDOWN_ALERT, MENU_MAIN_SHUTDOWN_ALERT);
            delay(2000);
            vext_disable();
            esp_deep_sleep_start();
        }
    }

    MainMenu mainMenu = {};
}

