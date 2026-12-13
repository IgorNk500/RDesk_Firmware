/* console/RNodeMode.hpp: header for console/RNodeMode.cpp
 * Console and backend loader for RNode mode
 *
 * RNODE MODE
 */
#ifndef _RNODE_MODE_HPP
#define _RNODE_MODE_HPP
#include <locale.h>
#include "BaseConsole.hpp"

// Reticulum Bridge namespace
namespace ReticulumBridge {

    // RNode mode console. Based on BaseConsole
    class RNodeMode : public BaseConsole {
    public:
        bool status; // Backend status

        RNodeMode(const char* n_title = MENU_RNODE_TITLE);

        bool begin();
        bool stop();

        void onClose(SmoothUI&) override;
    };

} // namespace ReticulumBridge

#endif // _RNODE_MODE_HPP