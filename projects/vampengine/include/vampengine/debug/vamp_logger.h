#pragma once
#include <vampengine/core/vamp_api.h>
#include <vampengine/core/vamp_literals.h>

/**
 * @file vamp_logger.h
 * @author Nikolaos Bampaliaris
 * @brief Loggin system public header file.
 *
 */

#define VAMP_LOGGER_LINE_MAX 1024


// Lowest level that gets compiled in, per configuration.
#if defined(VAMP_CONFIG_DEBUG)          // Memory and Debug
  #define VAMP_LOGGER_COMPILED_LEVEL 0  // TRACE and up

#elif defined(VAMP_CONFIG_PROFILING)
  #define VAMP_LOGGER_COMPILED_LEVEL 2  // INFO and up

#elif defined(VAMP_CONFIG_RELEASE)      // Release
  #define VAMP_LOGGER_COMPILED_LEVEL 4  // ERROR and up

#else
  #error Uknown configuration. Please add them to your compiler.

#endif

/**
 * @brief Logging levels.
 */
typedef enum VampLoggerLevel
{
  VAMP_LOGGER_LEVEL_TRACE, VAMP_LOGGER_LEVEL_DEBUG,
  VAMP_LOGGER_LEVEL_INFO, VAMP_LOGGER_LEVEL_WARN,
  VAMP_LOGGER_LEVEL_ERROR, VAMP_LOGGER_LEVEL_FATAL,
  VAMP_LOGGER_LEVEL_OFF
} VampLoggerLevel;

// Logging tags.
typedef uint64_t VampLoggerTagType;
#define VAMP_LOGGER_TAG_GENERAL  ((VampLoggerTagType)1 << 0)
#define VAMP_LOGGER_TAG_MEMORY   ((VampLoggerTagType)1 << 1)
#define VAMP_LOGGER_TAG_EVENTS   ((VampLoggerTagType)1 << 2)
#define VAMP_LOGGER_TAG_RENDERER ((VampLoggerTagType)1 << 3)
#define VAMP_LOGGER_TAG_ALL      (~(VampLoggerTagType)0)

#define VAMP_LOGGER_MAX_TAGS 64 //DO NOT FORGET 64 IS MAX

#define VAMP_LOGGER_CFG_VERSION 1
#define VAMP_LOGGER_CFG_VERSION_MIN 1
/**
 * @brief Logging configuration.
 */
typedef struct VampLoggerCfg
{
  VAMP_STRUCT_VERSION_FIELDS;
  VampLoggerLevel m_level;
  VampLoggerTagType m_enabled_tags;
} VampLoggerCfg;


/**
 * @brief Function for initializing the configuration struct.
 *
 * @param[out] p_cfg The configuration instance to write to.
 * @returns A vampengine status code.
 * @retval VAMP_STATUS_SUCCESS p_cfg was initialized successfully.
 * @retval VAMP_STATUS_POINTER_INVALID p_cfg is NULL. Nothing was written.
 */
inline static int32_t vampLoggerCfgInit(VampLoggerCfg * const p_cfg)
{
  if ( !p_cfg ) return VAMP_STATUS_POINTER_INVALID;

  p_cfg->vamp_struct_type_ = VAMP_STRUCT_TYPE_LOGGER_CFG;
  p_cfg->vamp_struct_version_ = VAMP_LOGGER_CFG_VERSION;
  p_cfg->m_level = VAMP_LOGGER_LEVEL_TRACE;
  p_cfg->m_enabled_tags = VAMP_LOGGER_TAG_ALL;

  return VAMP_STATUS_SUCCESS;
}

VAMP_C_BEGIN

/**
 * @brief Logger initialization function.
 *
 * Initializes the logger. This is called automatically
 * by the booting process of vampengine, but you can call
 * it yourself if you use it outside of the engine.
 *
 * @param[in] p_cfg The configuration instance or NULL for defaults.
 * @returns A vampengine status code.
 * @retval VAMP_STATUS_SUCCESS The logger was initialized.
 * @retval VAMP_STATUS_STRUCT_INVALID_TYPE p_cfg is not an instance of VampLoggerCfg.
 * @retval VAMP_STATUS_STRUCT_INVALID_VERSION p_cfg struct breaking change. Update and recompile.
 */
VAMP_API VAMP_RETURN_GUARD
int32_t vampLoggerInit(VampLoggerCfg *p_cfg);

/**
 * @brief Shuts the logger down and resets it to its state before vampLoggerInit.
 *
 * Turns testing mode off and clears the last line. Logging still works
 * afterwards with the defaults, but the other functions return
 * VAMP_STATUS_NOT_INITIALIZED until vampLoggerInit is called again.
 * Safe to call more than once, or without vampLoggerInit.
 */
VAMP_API void vampLoggerShutdown(void);

/**
 * @brief Set the level of the logger.
 *
 * @param[in] p_level The level to set to.
 * 
 * @returns A vampengine status code.
 * @retval VAMP_STATUS_SUCCESS The level was set.
 * @retval VAMP_STATUS_NOT_INITIALIZED The logger is not initialized.
 */
VAMP_API int32_t vampLoggerSetLevel(VampLoggerLevel p_level);

/**
 * @brief Get the level of the logger.
 *
 * @param[out] p_level The user instance to write to.
 * @returns A vampengine status code.
 * @retval VAMP_STATUS_SUCCESS The level was written to p_level.
 * @retval VAMP_STATUS_POINTER_INVALID p_level is NULL. Nothing was written.
 * @retval VAMP_STATUS_NOT_INITIALIZED The logger is not initialized.
 */
VAMP_API int32_t vampLoggerGetLevel(VampLoggerLevel *p_level);

/**
 * @brief Set the enabled tags of the logger.
 *
 * @param[in] p_tags The bitwise (ORed) mask of the tags.
 *
 * @returns A vampengine status code.
 * @retval VAMP_STATUS_SUCCESS The tags were set.
 * @retval VAMP_STATUS_NOT_INITIALIZED The logger is not initialized.
 */
VAMP_API int32_t vampLoggerSetEnabledTags(VampLoggerTagType p_tags);

/**
 * @brief Get the enabled tags mask of the logger.
 *
 * @param[out] p_tags The user instance to write to.
 * @returns A vampengine status code.
 * @retval VAMP_STATUS_SUCCESS The tags mask was written to p_tags.
 * @retval VAMP_STATUS_POINTER_INVALID p_tags is NULL. Nothing was written.
 * @retval VAMP_STATUS_NOT_INITIALIZED The logger is not initialized.
 */
VAMP_API int32_t vampLoggerGetEnabledTags(VampLoggerTagType *p_tags);

/**
 * @brief Turns testing mode on or off.
 *
 * In testing mode, log lines are not printed. The last one is kept instead,
 * without colors and with the time as 00:00:00, so tests can compare it
 * exactly. Turning it on or off clears the last line.
 *
 * @param[in] p_enable Non-zero to turn testing mode on, 0 to turn it off.
 *
 * @returns A vampengine status code.
 * @retval VAMP_STATUS_SUCCESS The flag was set.
 * @retval VAMP_STATUS_NOT_INITIALIZED The logger was not initialized.
 */
VAMP_API int32_t vampLoggerTestingOn(char p_enable);

/**
 * @brief The last line logged in testing mode.
 *
 * Writes the last log line into p_buffer. Check VAMP_LOGGER_LINE_MAX
 * for the max string line if you need it for the buffer. This is NOT THREAD SAFE.
 * Threads can replace the last logging line. Use this in single threaded unit tests.
 *
 * @param[out] p_buffer The line, without a trailing newline. An empty string if nothing
 *                      was logged since testing mode was turned on, for example because
 *                      the log was filtered out. Overwritten by the next log.
 *
 * @param[in] p_size The size of the buffer. Must be equal or greater of VAMP_LOGGER_LINE_MAX
 *
 * @returns A vampengine status code.
 * @retval VAMP_STATUS_SUCCESS The buffer was written successfully.
 * @retval VAMP_STATUS_NOT_INITIALIZED The logger was not initialized.
 * @retval VAMP_STATUS_POINTER_INVALID p_buffer is NULL. Nothing was written.
 * @retval VAMP_STATUS_BUFFER_TOO_SMALL p_size < VAMP_LOGGER_LINE_MAX.
 */
VAMP_API int32_t vampLoggerTestingGetLast(char *p_buffer, size_t p_size);


/**
 * @brief The logger's log function.
 *
 * This function is wrapped in macros, so it
 * should not be used directly.
 *
 * @param[in] p_file The filename.
 * @param[in] p_func The function name.
 * @param[in] p_line The line number.
 * @param[in] p_level The logging level.
 * @param[in] p_tags A bitmask for filtering logs with tags.
 * @param[in] p_format The printf() like format string.
 * @param[in] ... va_args.
 */
VAMP_VARIADIC_GUARD(6, 7) VAMP_API
void vampLoggerLog(
  const char *p_file,
  const char *p_func,
  int p_line,
  VampLoggerLevel p_level,
  VampLoggerTagType p_tags,
  const char *p_format,
  ...
);

/**
 * @brief The logger's assert log function.
 *
 * This function is wrapped in macros, so it
 * should not be used directly.
 *
 * @param[in] p_file The filename.
 * @param[in] p_func The function name.
 * @param[in] p_line The line number.
 * @param[in] p_cond The assertion condition stringified.
 * @param[in] p_format The printf() like format string.
 * @param[in] ... va_args.
 */
VAMP_VARIADIC_GUARD(5, 6) VAMP_API
void vampLoggerAssertLog(
  const char *p_file,
  const char *p_func,
  int p_line,
  const char *p_cond,
  const char *p_format,
  ...
);

VAMP_C_END


/**
 * @brief Macro helper for the logging macros.
 *
 * WARNING:: Do not call this directly.
 *
 * @param[in] level The level filter to be logged.
 * @param[in] tags The bitwised mask for tag filtering.
 * @param[in] cond If true, the log happens, otherwise nothing.
 * @param[in] ... printf() formatting string.
 */
#define VAMP_LOGGER_LOG_HELPER(level, tags, cond, ...)\
  do\
  {\
    if ( (cond) )\
      vampLoggerLog(__FILE__, __func__, __LINE__, level, tags, __VA_ARGS__);\
  } while(0)






/**
 * @brief The logging macros, one per level.
 *
 *   VAMP_LOGGER_TRACE(tags, format, ...)
 *   VAMP_LOGGER_DEBUG(tags, format, ...)
 *   VAMP_LOGGER_INFO(tags, format, ...)
 *   VAMP_LOGGER_WARN(tags, format, ...)
 *   VAMP_LOGGER_ERROR(tags, format, ...)
 *   VAMP_LOGGER_FATAL(tags, format, ...)
 *
 * Each has a _COND variant, which logs only when its
 * condition is true:
 *
 *   VAMP_LOGGER_WARN_COND(tags, cond, format, ...)
 *
 * tags is a mask of VAMP_LOGGER_TAG_* values, or 0 for
 * none. format is a printf-like format, checked by the
 * compiler, followed by its arguments.
 *
 * Levels compiled in, per build configuration:
 *   Memory, Debug: TRACE and up
 *   Profiling:     INFO and up
 *   Release:       ERROR and up
 * A level that isn't compiled in costs nothing, but
 * its arguments are still type-checked.
 *
 * Logs that are compiled in are then filtered at run
 * time by the level and tags set in the logger.
 *
 * Example:
 *
 *   VAMP_LOGGER_ERROR(
 *     VAMP_LOGGER_TAG_MEMORY,
 *     "allocation of %zu bytes failed", size
 *   );
 *
 *   VAMP_LOGGER_WARN_COND(
 *     VAMP_LOGGER_TAG_RENDERER,
 *     fps < 30,
 *     "low frame rate: %d", fps
 *   );
 *
 * WARNING:: no side effects in any argument, whether
 * the condition, the tags or the message arguments.
 * They are not evaluated when the level isn't
 * compiled in, or when a _COND condition is false.
 * So this calls next() in Debug, but not in Release:
 *
 *   VAMP_LOGGER_TRACE(tags, "next: %d", next());
 *
 * Do the work first, then log the result.
 */
#if VAMP_LOGGER_COMPILED_LEVEL <= 0
  #define VAMP_LOGGER_TRACE(tags, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_TRACE, tags, 1, __VA_ARGS__)

  #define VAMP_LOGGER_TRACE_COND(tags, cond, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_TRACE, tags, (cond), __VA_ARGS__)

#else
  #define VAMP_LOGGER_TRACE(tags, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_TRACE, tags, 1, __VA_ARGS__);\
    } while (0)

  #define VAMP_LOGGER_TRACE_COND(tags, cond, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_TRACE, tags, (cond), __VA_ARGS__);\
    } while (0)
#endif

#if VAMP_LOGGER_COMPILED_LEVEL <= 1
  #define VAMP_LOGGER_DEBUG(tags, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_DEBUG, tags, 1, __VA_ARGS__)

  #define VAMP_LOGGER_DEBUG_COND(tags, cond, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_DEBUG, tags, (cond), __VA_ARGS__)


#else
  #define VAMP_LOGGER_DEBUG(tags, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_DEBUG, tags, 1, __VA_ARGS__);\
    } while (0)

  #define VAMP_LOGGER_DEBUG_COND(tags, cond, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_DEBUG, tags, (cond), __VA_ARGS__);\
    } while (0)
#endif

#if VAMP_LOGGER_COMPILED_LEVEL <= 2
  #define VAMP_LOGGER_INFO(tags, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_INFO, tags, 1, __VA_ARGS__)

  #define VAMP_LOGGER_INFO_COND(tags, cond, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_INFO, tags, (cond), __VA_ARGS__)

#else
  #define VAMP_LOGGER_INFO(tags, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_INFO, tags, 1, __VA_ARGS__);\
    } while (0)

  #define VAMP_LOGGER_INFO_COND(tags, cond, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_INFO, tags, (cond), __VA_ARGS__);\
    } while (0)
#endif

#if VAMP_LOGGER_COMPILED_LEVEL <= 3
  #define VAMP_LOGGER_WARN(tags, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_WARN, tags, 1, __VA_ARGS__)

  #define VAMP_LOGGER_WARN_COND(tags, cond, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_WARN, tags, (cond), __VA_ARGS__)

#else
  #define VAMP_LOGGER_WARN(tags, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_WARN, tags, 1, __VA_ARGS__);\
    } while (0)

  #define VAMP_LOGGER_WARN_COND(tags, cond, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_WARN, tags, (cond), __VA_ARGS__);\
    } while (0)
#endif

#if VAMP_LOGGER_COMPILED_LEVEL <= 4
  #define VAMP_LOGGER_ERROR(tags, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_ERROR, tags, 1, __VA_ARGS__)

  #define VAMP_LOGGER_ERROR_COND(tags, cond, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_ERROR, tags, (cond), __VA_ARGS__)

#else
  #define VAMP_LOGGER_ERROR(tags, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_ERROR, tags, 1, __VA_ARGS__);\
    } while (0)

  #define VAMP_LOGGER_ERROR_COND(tags, cond, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_ERROR, tags, (cond), __VA_ARGS__);\
    } while (0)
#endif

#if VAMP_LOGGER_COMPILED_LEVEL <= 5
  #define VAMP_LOGGER_FATAL(tags, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_FATAL, tags, 1, __VA_ARGS__)

  #define VAMP_LOGGER_FATAL_COND(tags, cond, ...)\
    VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_FATAL, tags, (cond), __VA_ARGS__)

#else
  #define VAMP_LOGGER_FATAL(tags, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_FATAL, tags, 1, __VA_ARGS__);\
    } while (0)

  #define VAMP_LOGGER_FATAL_COND(tags, cond, ...)\
    do\
    {\
      if (0) VAMP_LOGGER_LOG_HELPER(VAMP_LOGGER_LEVEL_FATAL, tags, (cond), __VA_ARGS__);\
    } while (0)

#endif

