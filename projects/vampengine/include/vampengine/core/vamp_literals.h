#pragma once


// ==============|Function Return Status (-infinity -> 999)|============== //
#define VAMP_RANGE_STATUS_MIN                                 (-12)

#define VAMP_STATUS_ENUM_INVALID                              (-12)
#define VAMP_STATUS_INTERNAL_ERROR                            (-11) //Internal Engine Error.
#define VAMP_STATUS_STRUCT_INVALID_TYPE                       (-10)
#define VAMP_STATUS_STRUCT_INVALID_VERSION                    (-9)
#define VAMP_STATUS_POINTER_INVALID                           (-8)
#define VAMP_STATUS_OUT_OF_MEMORY                             (-7)
#define VAMP_STATUS_NOT_INITIALIZED                           (-6)
#define VAMP_STATUS_BUFFER_TOO_SMALL                          (-5)
#define VAMP_STATUS_BUFFER_OVERFLOW                           (-4)
#define VAMP_STATUS_BUFFER_UNDERFLOW                          (-3)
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



// ==================|Logger Enum (100 000 -> 100 009)|================== //
#define VAMP_RANGE_LOGGER_LEVEL_MIN                           100000

#define VAMP_LOGGER_LEVEL_TRACE                               100000
#define VAMP_LOGGER_LEVEL_DEBUG                               100001
#define VAMP_LOGGER_LEVEL_INFO                                100002
#define VAMP_LOGGER_LEVEL_WARN                                100003
#define VAMP_LOGGER_LEVEL_ERROR                               100004
#define VAMP_LOGGER_LEVEL_FATAL                               100005
#define VAMP_LOGGER_LEVEL_OFF                                 100006

#define VAMP_RANGE_LOGGER_LEVEL_MAX                           100006
// ==================|Logger Enum (100 000 -> 100 009)|================== //


