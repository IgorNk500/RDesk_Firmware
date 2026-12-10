/* ui/main.hpp: header for ui/main.cpp
 * UI menu for OLED display
 *
 * MAIN MENU
*/
#ifndef _MAIN_MENU_HPP
#define _MAIN_MENU_HPP
#include <locale.h>
#include <smooth.h>

#ifndef EXTERN
#define EXTERN extern
#endif

namespace ReticulumBridge {

    // Main Menu (ui/main.cpp)
    class MainMenu : public SmoothMenu {
    public:
        /// @param title Menu title
        MainMenu(const char* title = MENU_MAIN_TITLE);

    private:
        static void button_shutdown();
        static void button_shutdown_confirm(bool yes);
    };

    EXTERN MainMenu mainMenu;
}

#endif // _MAIN_MENU_HPP