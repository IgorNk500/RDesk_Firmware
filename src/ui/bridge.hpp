/* ui/bridge.hpp: header for ui/bridge.cpp
 * UI menu for OLED display
 *
 * BRIDGE MENU
*/
#ifndef _BRIDGE_MENU_HPP
#define _BRIDGE_MENU_HPP
#include <locale.h>
#include <smooth.h>

#ifndef EXTERN
#define EXTERN extern
#endif

// Reticulum Bridge namespace
namespace ReticulumBridge {

    // Bridge Menu (ui/bridge.cpp)
    class BridgeMenu : public SmoothMenu {
    public:
        /// @param title Menu title
        BridgeMenu(const char* title = MENU_BRIDGE_TITLE);
    
    protected:
        // Variables for toggles
        bool lora_enabled;
        bool wifi_enabled;
        bool bluetooth_enabled;
    };

    EXTERN BridgeMenu bridgeMenu;
}

#endif // _BRIDGE_MENU_HPP