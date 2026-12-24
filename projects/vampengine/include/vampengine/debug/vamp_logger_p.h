#pragma once
#include "vamp_logger.h"

#if defined(_WIN32)
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#endif

#define VAMP_LOGGER_COLOR_GREY   "\x1b[37m"
#define VAMP_LOGGER_COLOR_WHITE  "\x1b[97m"
#define VAMP_LOGGER_COLOR_RED    "\x1b[31m"
#define VAMP_LOGGER_COLOR_GREEN  "\x1b[32m"
#define VAMP_LOGGER_COLOR_YELLOW "\x1b[33m"
#define VAMP_LOGGER_COLOR_BLUE   "\x1b[34m"
#define VAMP_LOGGER_COLOR_PURPLE "\x1b[35m"
#define VAMP_LOGGER_COLOR_CYAN   "\x1b[36m"
#define VAMP_LOGGER_COLOR_RESET  "\x1b[0m"


#define VAMP_LOGGER_LEVEL_STR_OFF "OFF"
#define VAMP_LOGGER_LEVEL_STR_TRACE "TRACE"
#define VAMP_LOGGER_LEVEL_STR_DEBUG "DEBUG"
#define VAMP_LOGGER_LEVEL_STR_INFO "INFO"
#define VAMP_LOGGER_LEVEL_STR_WARN "WARN"
#define VAMP_LOGGER_LEVEL_STR_ERROR "ERROR"
#define VAMP_LOGGER_LEVEL_STR_FATAL "FATAL"

typedef struct VampLogger
{
  int32_t           m_level;
  VampLoggerTagType m_enabled_tags;
  char m_testing;
} VampLogger;

