#pragma once

/**
 * @file vamp_literals.h
 * @author Nikolaos Bampaliaris
 * @brief Literals, enums and more.
 */

/*
 * Every constant here is a unique int32_t in a reserved
 * range, shown in each section's banner:
 *
 *   Statuses       -inf .. 999      (0 = success,
 *                                    errors negative)
 *   Struct types   1000 .. 99 999
 *   Enums          100 000 and up, 1000 per group
 *
 * Rules:
 * - Published values never change and are never reused.
 * - Append with the next free number; keep a group
 *   contiguous (VAMP_GUARD_ENUM checks MIN..MAX).
 * - VAMP_RANGE_*_MIN/_MAX mark the first and last value
 *   defined so far: move MAX when appending.
 * - A group known to be large takes several consecutive
 *   blocks when it is created; a block can't grow later.
 * - Negative values go in parentheses.
 * - Bitmasks (powers of two) don't belong here.
 */




// ==============|Function Return Status (-infinity -> 999)|============== //
#define VAMP_RANGE_STATUS_MIN                                 (-16)

#define VAMP_STATUS_MEM_LENGTH_TOO_BIG_OR_ZERO                (-16)
#define VAMP_STATUS_MEM_INFO_CALL_FAILED                      (-15)
#define VAMP_STATUS_ENUM_INVALID                              (-14)
#define VAMP_STATUS_INTERNAL_ERROR                            (-13) //Internal Engine Error.
#define VAMP_STATUS_STRUCT_INVALID_TYPE                       (-12)
#define VAMP_STATUS_STRUCT_INVALID_VERSION                    (-11)
#define VAMP_STATUS_POINTER_INVALID                           (-10)
#define VAMP_STATUS_OUT_OF_MEMORY                             (-9)
#define VAMP_STATUS_NOT_INITIALIZED                           (-8)
#define VAMP_STATUS_BUFFER_TOO_SMALL                          (-7)
#define VAMP_STATUS_BUFFER_OVERFLOW                           (-6)
#define VAMP_STATUS_BUFFER_UNDERFLOW                          (-5)
#define VAMP_STATUS_MEM_UNCOMMIT_FAILED                       (-4)
#define VAMP_STATUS_MEM_COMMIT_FAILED                         (-3)
#define VAMP_STATUS_MEM_RESERVE_FAILED                        (-2)
#define VAMP_STATUS_MEM_FREE_FAILED                           (-1)
#define VAMP_STATUS_SUCCESS                                     0

#define VAMP_RANGE_STATUS_MAX                                   0

// ==============|Function Return Status (-infinity -> 999)|============== //


// ====================|Struct Type (1000 -> 99 999)|==================== //
#define VAMP_RANGE_STRUCT_TYPE_MIN                            1000

#define VAMP_STRUCT_TYPE_LOGGER_CFG                           1000

#define VAMP_RANGE_STRUCT_TYPE_MAX                            1000
// ====================|Struct Type (1000 -> 99 999)|==================== //



// ==================|Logger Enum (100 000 -> 100 999)|================== //
#define VAMP_RANGE_LOGGER_LEVEL_MIN                           100000

#define VAMP_LOGGER_LEVEL_TRACE                               100000
#define VAMP_LOGGER_LEVEL_DEBUG                               100001
#define VAMP_LOGGER_LEVEL_INFO                                100002
#define VAMP_LOGGER_LEVEL_WARN                                100003
#define VAMP_LOGGER_LEVEL_ERROR                               100004
#define VAMP_LOGGER_LEVEL_FATAL                               100005
#define VAMP_LOGGER_LEVEL_OFF                                 100006

#define VAMP_RANGE_LOGGER_LEVEL_MAX                           100006
// ==================|Logger Enum (100 000 -> 100 999)|================== //



// =============|Memory Protection Enum (101 000 -> 101 999)|============ //
#define VAMP_RANGE_MEM_PROT_MIN                               101000

#define VAMP_MEM_PROT_NONE                                    101000
#define VAMP_MEM_PROT_EXECUTE                                 101001
#define VAMP_MEM_PROT_READ                                    101002
#define VAMP_MEM_PROT_READ_WRITE                              101003

#define VAMP_RANGE_MEM_PROT_MAX                               101003
// =============|Memory Protection Enum (101 000 -> 101 999)|============ //


// ===============|Memory Access Enum (102 000 -> 102 999)|============== //
#define VAMP_RANGE_MEM_ACCESS_MIN                             102000

#define VAMP_MEM_ACCESS_PRIVATE                               102000

#define VAMP_RANGE_MEM_ACCESS_MAX                             102000
// ===============|Memory Access Enum (102 000 -> 102 999)|============== //


