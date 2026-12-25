// reticulum_backend/logging.h
// Logging define for microReticulum
// Include before microReticulum!
#pragma once
#include <config.h>

#ifdef CONFIG_RNS_LOG_LEVEL_NONE
#define RNS_LOG_LEVEL 0
#elifdef CONFIG_RNS_LOG_LEVEL_CRITICAL
#define RNS_LOG_LEVEL 1
#elifdef CONFIG_RNS_LOG_LEVEL_ERROR
#define RNS_LOG_LEVEL 2
#elifdef CONFIG_RNS_LOG_LEVEL_WARNING
#define RNS_LOG_LEVEL 3
#elifdef CONFIG_RNS_LOG_LEVEL_NOTICE
#define RNS_LOG_LEVEL 4
#elifdef CONFIG_RNS_LOG_LEVEL_INFO
#define RNS_LOG_LEVEL 5
#elifdef CONFIG_RNS_LOG_LEVEL_VERBOSE
#define RNS_LOG_LEVEL 6
#elifdef CONFIG_RNS_LOG_LEVEL_DEBUG
#define RNS_LOG_LEVEL 7
#elifdef CONFIG_RNS_LOG_LEVEL_TRACE
#define RNS_LOG_LEVEL 8
#warning Enabled high, not recommended log level: TRACE
#elifdef CONFIG_RNS_LOG_LEVEL_MEM
#define RNS_LOG_LEVEL 9
#warning Enabled high, not recommended log level: MEM
#endif

//#include <microReticulum/Log.h>
