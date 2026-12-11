// Special macroses for UI
#ifndef _UI_SPECIALS_H
#define _UI_SPECIALS_H

// To string converter
#define TO_STR_IMPL(x) #x
#define TO_STR(x) TO_STR_IMPL(x)

// Version converter
#define versionize(version) "v" version

// addInfo() header
#define ui_header(title) "-----" title "-----"

// Button for menu
#define ui_menubutton(name) name " >"

// Console information
#define console_info(text) "[" text "]"



#pragma region LOGGING
// Logging macroses

#define log(text, level) "[  " level "  ]: " text

#define log_info(text) log(text, "INFO")
#define log_warning(text) log(text, "WARN")
#define log_error(text) log(text, "ERR ")
#define log_critical(text) log(text, "CRIT")

#pragma endregion

#endif // _UI_SPECIALS_H