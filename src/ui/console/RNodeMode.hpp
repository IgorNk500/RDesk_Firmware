/* console/RNodeMode.hpp: header for console/RNodeMode.cpp
 * Console and backend loader for RNode mode
 *
 * RNODE MODE
 */
#ifndef _RNODE_MODE_HPP
#define _RNODE_MODE_HPP
#include <locale.h>
#include "BaseConsole.hpp"

#ifndef EXTERN
#define EXTERN extern
#endif

// Reticulum Bridge namespace
namespace ReticulumBridge {

    // RNode mode console. Based on BaseConsole
    class RNodeMode : public BaseConsole {
    public:
        bool status; // Backend status

        RNodeMode(const char* n_title = MENU_RNODE_TITLE);

        bool begin();
        bool stop();

        void onOpen(SmoothUI&) override;
        void onClose(SmoothUI&) override;
    };

    EXTERN RNodeMode rnodeMode;

} // namespace ReticulumBridge

#endif // _RNODE_MODE_HPP