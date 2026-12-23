#include <vampengine/core/memory/vamp_memory.h>
#include <vampengine/core/vamp_literals.h>

#ifdef __linux__
#include <sys/mman.h>

static int32_t vampLinuxRamReserve(
  void **p_ptr_holder,
  size_t p_length,
  VampMemProtectionE p_protection,
  VampMemAccessE p_access
);

static int32_t vampLinuxRamFree(
  void **p_ptr_holder,
  size_t p_length
);

#endif


int32_t vampRamReserve(
  void **p_ptr_holder,
  size_t p_length,
  VampMemProtectionE p_protection,
  VampMemAccessE p_access
)
{
  #ifdef __linux__
  return vampLinuxRamReserve(
    p_ptr_holder,
    p_length,
    p_protection,
    p_access
  );

  #else
    #error Platform is not supported.
  #endif
}

int32_t vampRamFree(
  void **p_ptr_holder,
  size_t p_length
)
{
  #ifdef __linux__
  return vampLinuxRamFree(
    p_ptr_holder,
    p_length
  );

  #else
    #error Platform is not supported.
  #endif
}




#ifdef __linux__
static int32_t vampLinuxRamReserve(
  void **p_ptr_holder,
  size_t p_length,
  VampMemProtectionE p_protection,
  VampMemAccessE p_access
)
{
  if ( !p_ptr_holder ) return VAMP_STATUS_POINTER_INVALID;

  int prot_mask = PROT_NONE;
  switch (p_protection)
  {
    case VAMP_MEM_PROT_EXECUTE    : prot_mask = PROT_EXEC; break;
    case VAMP_MEM_PROT_READ       : prot_mask = PROT_READ; break;
    case VAMP_MEM_PROT_READ_WRITE : prot_mask = PROT_READ | PROT_WRITE; break;
    default: break;
  }

  int flags = MAP_ANONYMOUS;
  switch (p_access)
  {
    case VAMP_MEM_ACCESS_PRIVATE: flags = flags | MAP_PRIVATE; break;
    case VAMP_MEM_ACCESS_SHARED : flags = flags | MAP_SHARED; break;
    default: break;
  }

  *p_ptr_holder = mmap(
      NULL,
      p_length,
      prot_mask,
      flags,
      -1,
      0
  );

  if (*p_ptr_holder == MAP_FAILED)
  {
    *p_ptr_holder = NULL;
    return VAMP_STATUS_MEM_RESERVE_FAILED;
  }

  return VAMP_STATUS_SUCCESS;
}

static int32_t vampLinuxRamFree(
  void **p_ptr_holder,
  size_t p_length
)
{
  if ( !p_ptr_holder ) return VAMP_STATUS_POINTER_INVALID;

  int status = munmap(*p_ptr_holder, p_length);

  if (status != 0) return VAMP_STATUS_MEM_FREE_FAILED;

  return VAMP_STATUS_SUCCESS;
}
#endif
