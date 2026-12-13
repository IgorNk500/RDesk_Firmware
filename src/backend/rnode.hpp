/* backend/rnode/emulator.hpp: header for backend/rnode/emulator.cpp
 * RNode protocol emulation via KISS protocol and NimBLE library
 *
 * KISS - Keep It Simple, Stupid
 */
#ifndef _RNODE_EMULATOR
#define _RNODE_EMULATOR
#include "ui/console/BaseConsole.hpp" // Logging

#ifndef EXTERN
#define EXTERN extern
#endif

// Control and info functions
namespace RNode {

#pragma region Functions

/*!
 *  @brief Set new logging console
 *   @param new_console BaseConsole logging console for current mode
 *   @note !!! WARNING !!! SET CONSOLE BEFORE begin() call!
 */
EXTERN void set_console(ReticulumBridge::BaseConsole *new_console);

/*!
 *  @brief Configure and run backend
 *   @return Status: `true` - completed; `false` - set console via set_console() 
 */
EXTERN bool begin();

/*!
 *  @brief Stop backend normally
 *   @return Status: `true` - completed; `false` - backend not running
 */
EXTERN bool end();

#pragma endregion // Functions


#pragma region Additional functions

EXTERN bool isDeviceConnected();
EXTERN bool getRadioState();

#pragma endregion // Additional functions

} // namespace RNode

#endif // _RNODE_EMULATOR