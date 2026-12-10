// rnode/commands.h
// RNode commands enumerated class (constexpr)
#ifndef _RNODE_COMMANDS
#define _RNODE_COMMANDS
#include <cstdint>

/*
#define CMD_DATA        0x00
#define CMD_FREQUENCY   0x01
#define CMD_BANDWIDTH   0x02
#define CMD_TXPOWER     0x03
#define CMD_SF          0x04
#define CMD_CR          0x05
#define CMD_RADIO_STATE 0x06
#define CMD_RADIO_LOCK  0x07
#define CMD_DETECT      0x08
#define CMD_LEAVE       0x0A
...
#define CMD_READY       0x0F
*/

/// @brief RNode commands definition in constexpr enumerated class format
constexpr enum class RNodeCommand : uint8_t {
    Data       = 0x00,
    Frequency  = 0x01,
    BandWidth  = 0x02,
    TXPower    = 0x03,
    SF         = 0x04,
    CR         = 0x05,
    RadioState = 0x06,
    RadioLock  = 0x07,
    Detect     = 0x08,
    Leave      = 0x0A,
    Ready      = 0x0F,

    // Additional commands
    Board      = 0x47,
    Platform   = 0x48,
    MCU        = 0x49,
    FWVersion  = 0x50
    /*
    #define CMD_BOARD       0x47
    #define CMD_PLATFORM    0x48
    #define CMD_MCU         0x49
    #define CMD_FW_VERSION  0x50
    */

};

#define RNODECMD_DATA        RNodeCommand::Data
#define RNODECMD_FREQUENCY   RNodeCommand::Frequency
#define RNODECMD_BANDWIDTH   RNodeCommand::BandWidth
#define RNODECMD_TXPOWER     RNodeCommand::TXPower
#define RNODECMD_SF          RNodeCommand::SF
#define RNODECMD_CR          RNodeCommand::CR
#define RNODECMD_RADIO_STATE RNodeCommand::RadioState
#define RNODECMD_RADIO_LOCK  RNodeCommand::RadioLock
#define RNODECMD_DETECT      RNodeCommand::Detect
#define RNODECMD_LEAVE       RNodeCommand::Leave
//...
#define RNODECMD_READY       RNodeCommand::Ready
// ...
#define RNODECMD_BOARD       RNodeCommand::Board
#define RNODECMD_PLATFORM    RNodeCommand::Platform
#define RNODECMD_MCU         RNodeCommand::MCU
#define RNODECMD_FW_VERSION  RNodeCommand::FWVersion

// DETECT specials
#define RNODECMD_DETECT_REQ  0x73
#define RNODECMD_DETECT_RESP 0x46

#endif // _RNODE_COMMANDS