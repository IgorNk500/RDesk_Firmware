/* en_US.h
 * Localization file
 *
 * Localization ID format:
 *      #define SECTION_CLASS_FIELD
 */
#ifndef _LOCALE_H
#define _LOCALE_H


///// CURRENT LANGUAGE: ENGLISH (US) /////

#pragma region MAIN MENU

#define MENU_MAIN_TITLE                    "Reticulum Bridge"
#define MENU_MAIN_BRIDGE                   "Bridge mode"
#define MENU_MAIN_RNODE                    "LoRa RNode mode"
#define MENU_MAIN_SETTINGS                 "Settings"
#define MENU_MAIN_SHUTDOWN                 "Shutdown"
#define MENU_MAIN_SHUTDOWN_CONFIRM_TEXT    "Shutdown?"
#define MENU_MAIN_SHUTDOWN_CONFIRM_SUBTEXT "After shutdown you can disable the power"
#define MENU_MAIN_SHUTDOWN_ALERT           "Shutting down..."

#pragma endregion


#pragma region BRIDGE MENU

#define MENU_BRIDGE_TITLE           "Bridge mode"
#define MENU_BRIDGE_SETUP_TITLE     "Transport configuration"
#define MENU_BRIDGE_SETUP_LORA      "LoRa"
#define MENU_BRIDGE_SETUP_WIFI      "Wi-Fi"
#define MENU_BRIDGE_SETUP_BLUETOOTH "Bluetooth"
#define MENU_BRIDGE_NEXT            "Next"

#pragma endregion


#pragma region RNODE MENU

#define MENU_RNODE_TITLE "LoRa RNode mode"
#define MENU_RNODE_TEXT  "All ready. Continue?"

#pragma endregion


#pragma region SETTINGS

#define MENU_SETTINGS_TITLE "Settings"

#pragma endregion


#pragma region BASE CONSOLE

#define CONSOLE_AUTOSCROLL "AUTO"

#pragma endregion


#pragma region VIRTUAL KEYBOARD

#define KEYBOARD_TITLE        "Keyboard"
#define KEYBOARD_SHIFT        "Sh"
#define KEYBOARD_MODE_SPECIAL "123"
#define KEYBOARD_MODE_SYMBOLS "ABC"

#pragma endregion


#pragma region SHARED LOCALES

#define MENU_SHARED_NAME "Reticulum Bridge"
#define MENU_SHARED_YES  "Yes"
#define MENU_SHARED_NO   "No"

#pragma endregion


#endif // _LOCALE_H
