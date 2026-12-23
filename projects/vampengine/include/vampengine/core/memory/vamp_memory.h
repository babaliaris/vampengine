#pragma once
#include <vampengine/core/vamp_api.h>

typedef enum VampMemProtectionE
{
  VAMP_MEM_PROT_NONE,
  VAMP_MEM_PROT_EXECUTE,
  VAMP_MEM_PROT_READ,
  VAMP_MEM_PROT_READ_WRITE
} VampMemProtectionE;

typedef enum VampMemAccessE
{
  VAMP_MEM_ACCESS_PRIVATE,
  VAMP_MEM_ACCESS_SHARED
} VampMemAccessE;



VAMP_C_BEGIN

VAMP_API int32_t vampRamReserve(
  void **p_ptr_holder,
  size_t p_length,
  VampMemProtectionE p_protection,
  VampMemAccessE p_access
);

VAMP_API int32_t vampRamFree(
  void **p_ptr_holder,
  size_t p_length
);

VAMP_C_END

