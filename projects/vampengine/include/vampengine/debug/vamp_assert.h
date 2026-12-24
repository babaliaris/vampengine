#pragma once
#include <vampengine/debug/vamp_logger.h>
#include <stdlib.h>

#if defined(VAMP_CONFIG_MEMORY) || defined (VAMP_CONFIG_DEBUG)

  /**
  * @brief Checks a condition that must always be true.
  *
  * In Memory and Debug builds, a false condition logs
  * an [ASSERT] line with the file, function, line, the
  * condition as written and the optional message, then
  * calls abort(). The engine is not shut down: its
  * state is broken, and the OS reclaims everything the
  * process owned. A debugger stops right at the abort.
  *
  * In Profiling and Release builds, the condition is
  * type-checked but never evaluated, and the assert
  * costs nothing.
  *
  * Use the message to say what the values actually
  * were, so the log explains the failure:
  *
  *   VAMP_ASSERT(a == b, "got a=%d and b=%d", a, b);
  *
  * WARNING: never put work in the condition. It does
  * not run in Profiling and Release, so this skips the
  * init in those builds:
  *
  *   VAMP_ASSERT(vampLoggerInit(NULL)
  *               == VAMP_STATUS_SUCCESS);
  *
  * Do the work first, then assert on the result.
  *
  * @param cond The condition that must be true.
  * @param ...  Optional printf-like message: a string
  *             literal format, then its arguments.
  *             It must be a literal, not a variable,
  *             because the macro joins it with " ".
  */
  #define VAMP_ASSERT(cond, ...)\
    do\
    {\
      if( !(cond) )\
      {\
        vampLoggerAssertLog(\
          __FILE__,\
          __func__,\
          __LINE__,\
          #cond,\
          " "__VA_ARGS__\
          );\
        abort();\
      }\
    } while(0)


#else
  #define VAMP_ASSERT(cond, ...)\
    do\
    {\
      if( 0 )\
      {\
        (void)(cond);\
        vampLoggerAssertLog(\
          __FILE__,\
          __func__,\
          __LINE__,\
          #cond,\
          " "__VA_ARGS__\
          );\
        abort();\
      }\
    } while(0)

#endif

