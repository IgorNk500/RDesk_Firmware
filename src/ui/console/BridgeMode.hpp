/* console/BridgeMode.hpp: header for console/BridgeMode.cpp
 * Console and backend loader for Bridge mode
 *
 * BRIDGE MODE
 */
#ifndef _BRIDGE_MODE_HPP
#define _BRIDGE_MODE_HPP
#include "BaseConsole.hpp"

#include <locale.h>
#include "BaseConsole.hpp"

#ifndef EXTERN
#define EXTERN extern
#endif

// Reticulum Bridge namespace
namespace ReticulumBridge {

    // RNode mode console. Based on BaseConsole
    class BridgeMode : public BaseConsole {
    public:
        bool status; // Backend status

        BridgeMode(const char* n_title = MENU_BRIDGE_TITLE);

        bool begin();
        bool stop();

        void onOpen(SmoothUI&) override;
        void onClose(SmoothUI&) override;
    };

    EXTERN BridgeMode bridgeMode;

} // namespace ReticulumBridge

#endif // _BRIDGE_MODE_HPP