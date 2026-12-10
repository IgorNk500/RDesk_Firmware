/* ui/rnode.hpp: header for ui/rnode.cpp
 * UI menu for OLED display
 *
 * RNODE MENU
*/
#ifndef _RNODE_MENU_HPP
#define _RNODE_MENU_HPP
#include <locale.h>
#include <smooth.h>

#ifndef EXTERN
#define EXTERN extern
#endif

// Reticulum Bridge namespace
namespace ReticulumBridge {

    // RNode Menu (ui/rnode.cpp)
    class RNodeMenu : public SmoothMenu {
    public:
        /// @param title Menu title
        RNodeMenu(const char* title = MENU_RNODE_TITLE);
    };

    EXTERN RNodeMenu rnodeMenu;
}

#endif // _RNODE_MENU_HPP