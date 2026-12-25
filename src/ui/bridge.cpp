/* ui/bridge.cpp
 * UI menu for OLED display
 *
 * BRIDGE MENU
*/
#include "bridge.hpp"

#include <copyright.h>
#include <version_overwrite.h>
#include <ui_specials.h>

// Reticulum Bridge namespace
namespace ReticulumBridge {

    // Bridge Menu (ui/bridge.cpp)
    /// @param title Menu title
    BridgeMenu::BridgeMenu(const char* title) : SmoothMenu(title) {
        // Initialize components
#pragma region MENU

        addInfo(ui_header(MENU_BRIDGE_SETUP_TITLE), "");
        addToggle(MENU_BRIDGE_SETUP_LORA, &this->lora_enabled);
        addToggle(MENU_BRIDGE_SETUP_WIFI, &this->wifi_enabled);
        addToggle(MENU_BRIDGE_SETUP_BLUETOOTH, &this->bluetooth_enabled);

        //addMenu(MENU_BRIDGE_NEXT, );

        #ifdef MENU_SHARED_NAME
        addInfo(MENU_SHARED_NAME, versionize(VERSION));
        #endif

        #ifdef MENU_SHARED_COPYRIGHT
        addInfo(MENU_SHARED_COPYRIGHT, "");
        #endif

#pragma endregion

    }

    BridgeMenu bridgeMenu = {};
}
