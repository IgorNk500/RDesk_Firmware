/* your_lang.h
 * Localization file
 *
 * Localization ID format:
 *      #define SECTION_CLASS_FIELD
 */
#ifndef _LOCALE_H
#define _LOCALE_H


///// CURRENT LANGUAGE: NOT-STATED (NS) /////

#pragma region MAIN MENU

#define MENU_MAIN_TITLE                    ""
#define MENU_MAIN_BRIDGE                   ""
#define MENU_MAIN_RNODE                    ""
#define MENU_MAIN_SETTINGS                 ""
#define MENU_MAIN_SHUTDOWN                 ""
#define MENU_MAIN_SHUTDOWN_CONFIRM_TEXT    ""
#define MENU_MAIN_SHUTDOWN_CONFIRM_SUBTEXT ""
#define MENU_MAIN_SHUTDOWN_ALERT           ""

#pragma endregion


#pragma region BRIDGE MENU

#define MENU_BRIDGE_TITLE           ""
#define MENU_BRIDGE_SETUP_TITLE     ""
#define MENU_BRIDGE_SETUP_LORA      ""
#define MENU_BRIDGE_SETUP_WIFI      ""
#define MENU_BRIDGE_SETUP_BLUETOOTH ""
#define MENU_BRIDGE_NEXT            ""

#pragma endregion


#pragma region RNODE MENU

#define MENU_RNODE_TITLE ""
#define MENU_RNODE_TEXT  ""

#pragma endregion


#pragma region SETTINGS

#define MENU_SETTINGS_TITLE ""

#pragma endregion


#pragma region BASE CONSOLE

#define CONSOLE_AUTOSCROLL ""

#pragma endregion


#pragma region VIRTUAL KEYBOARD

#define KEYBOARD_TITLE        ""
#define KEYBOARD_SHIFT        ""
#define KEYBOARD_MODE_SPECIAL ""
#define KEYBOARD_MODE_SYMBOLS ""

#pragma endregion


#pragma region SHARED LOCALES

#define MENU_SHARED_NAME ""
#define MENU_SHARED_YES  ""
#define MENU_SHARED_NO   ""

#ifndef NO_TRANSLATION_COPYRIGHT // You can disable translation copyright
// Enter here translator's name and translation year
// ex.: Copyright (c) 2026 John Doe
#define MENU_SHARED_TRANSLATION_COPYRIGNT ""
#endif

#pragma endregion


#endif // _LOCALE_H
