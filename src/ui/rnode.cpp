/* ui/rnode.cpp
 * UI menu for OLED display
 *
 * RNODE MENU
*/
#include "rnode.hpp"

#include <copyright.h>
#include <version_overwrite.h>
#include <ui_specials.h>

#include "console/RNodeMode.hpp"

// Reticulum Bridge namespace
namespace ReticulumBridge {

    // RNode Menu (ui/rnode.cpp)
    /// @param title Menu title
    RNodeMenu::RNodeMenu(const char* title) : SmoothMenu(title) {
        // Initialize components
#pragma region MENU

        addInfo(MENU_RNODE_TEXT, "");

        addMenu(MENU_BRIDGE_NEXT, &ReticulumBridge::rnodeMode);

        #ifdef MENU_SHARED_NAME
        addInfo(MENU_SHARED_NAME, versionize(VERSION));
        #endif

        #ifdef MENU_SHARED_COPYRIGHT
        addInfo(MENU_SHARED_COPYRIGHT, "");
        #endif

#pragma endregion

    }

    RNodeMenu rnodeMenu = {};
}
