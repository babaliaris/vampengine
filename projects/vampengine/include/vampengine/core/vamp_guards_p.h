#pragma once
#include "vamp_literals.h"

/**
 * @brief Validates a public struct at the start of an engine function.
 *
 * Every public struct starts with VAMP_STRUCT_VERSION_FIELDS, filled in by
 * its Init function, which is compiled into the client. So the struct carries
 * the type and version of the header the client was built with, and the
 * engine can check it against what it supports.
 *
 * On failure, the guard returns the status code from the calling function.
 * @see vamp_literals.h
 *
 * Versioning rules for every public struct:
 * - Adding a field (only at the end): increase its VERSION.
 * - Breaking change (removing, reordering or resizing a field): increase its
 *   VERSION and set its MIN_VERSION to the same value.
 * - Never reuse or decrease a version number.
 *
 * @param struct_ptr  Pointer to the struct to check (evaluated multiple times).
 * @param type        The expected type from vamp_literals.h.
 * @param version     The engine's current version of the struct.
 * @param version_min The oldest version the engine still supports.
 *
 * @retval VAMP_STATUS_POINTER_INVALID         struct_ptr is NULL.
 * @retval VAMP_STATUS_STRUCT_INVALID_TYPE     Wrong struct, or it was never initialized.
 * @retval VAMP_STATUS_STRUCT_INVALID_VERSION  Older than version_min (a breaking change
 *                                             since the client was built) or newer than
 *                                             version (built against a newer engine).
 *                                             Rebuild the client against this engine.
 */
#define VAMP_GUARD_STRUCT(struct_ptr, type, version, version_min)\
  do\
  {\
    if ( !(struct_ptr) ) return VAMP_STATUS_POINTER_INVALID;\
    \
    if ( (struct_ptr)->vamp_struct_type_ != (type) )\
      return VAMP_STATUS_STRUCT_INVALID_TYPE;\
    \
    if (\
      (struct_ptr)->vamp_struct_version_ < (version_min) ||\
      (struct_ptr)->vamp_struct_version_ > (version)\
    )\
      return VAMP_STATUS_STRUCT_INVALID_VERSION;\
  } while (0)



/**
 * @brief Leaves the calling function with
 *        VAMP_STATUS_POINTER_INVALID if ptr is NULL.
 *
 * Meant for the pointer parameters of public functions,
 * checked at the top before any work is done. The
 * calling function must return an int32_t status.
 *
 * @param ptr The pointer to check (evaluated once).
 *
 * @retval VAMP_STATUS_POINTER_INVALID ptr is NULL.
 *
 * Example:
 * @code
 * int32_t vampFoo(void **p_out)
 * {
 *   VAMP_GUARD_POINTER(p_out);
 *   ...
 * }
 * @endcode
 */
#define VAMP_GUARD_POINTER(ptr)\
  do\
  {\
    if ( !(ptr) )\
      return VAMP_STATUS_POINTER_INVALID;\
  } while (0)


/**
 * @brief Leaves the calling function with
 *        VAMP_STATUS_ENUM_INVALID if value is outside
 *        [min, max].
 *
 * Meant for the enum parameters of public functions. An
 * enum is only an int at runtime, so a caller can pass
 * any value: a cast, an uninitialized variable, or a
 * binding from another language. Pass the first and the
 * last constant of the enum as min and max. This only
 * works if the constants in between are contiguous (no
 * gaps). When a constant is appended to the enum, update
 * max in every guard that checks it.
 *
 * The calling function must return an int32_t status.
 *
 * All three arguments should have the same signedness:
 * - Comparing signed with unsigned converts the signed
 *   value to unsigned (-Wsign-compare).
 * - An unsigned value checked against a min of 0 is
 *   never below it (-Wtype-limits).
 * Both warnings are fatal in this project.
 *
 * WARNING: value is evaluated twice. Pass a plain
 * variable, never an expression with side effects.
 *
 * @param value The value to check.
 * @param min   The lowest valid value.
 * @param max   The highest valid value.
 *
 * @retval VAMP_STATUS_ENUM_INVALID value is below min or
 *                                  above max.
 *
 * Example:
 * @code
 * VAMP_GUARD_ENUM(
 *   p_log_level,
 *   VAMP_RANGE_LOGGER_LEVEL_MIN,
 *   VAMP_RANGE_LOGGER_LEVEL_MAX
 * );
 * @endcode
 */
#define VAMP_GUARD_ENUM(value, min, max)\
  do\
  {\
    if ( (value) < (min) || (value) > (max) )\
      return VAMP_STATUS_ENUM_INVALID;\
  } while (0)
