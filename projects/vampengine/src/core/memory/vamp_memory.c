#ifdef __linux__
  #define _DEFAULT_SOURCE
#endif


#include <vampengine/core/memory/vamp_memory.h>
#include <vampengine/core/vamp_guards_p.h>

#ifdef __linux__
#include <sys/mman.h>
#include <unistd.h>

static int32_t vampLinuxRamReserve(
  void **p_ptr_holder,
  size_t p_length,
  int32_t p_access,
  size_t *p_reserved
);

static int32_t vampLinuxRamCommit(
  void *p_ptr,
  size_t p_length,
  int32_t p_protection,
  size_t *p_commited
);

static int32_t vampLinuxRamUnCommit(
  void *p_ptr,
  size_t p_length
);

static int32_t vampLinuxRamFree(
  void **p_ptr_holder,
  size_t p_length
);

#endif


static size_t vampRoundUpToPageSize(size_t p_size, size_t p_page)
{
  return (p_size + p_page - 1) / p_page * p_page;
}

#define VAMPMEM_CHECK_LENGTH(length, page_size)\
  do\
  {\
    if (\
        (length) > SIZE_MAX - ((page_size) - 1) ||\
        (length) == 0\
    )\
      return VAMP_STATUS_MEM_LENGTH_TOO_BIG_OR_ZERO;\
  } while(0)



int32_t vampRamGetPageSize(long *p_size)
{
  VAMP_GUARD_POINTER(p_size);
  *p_size = 0;

  #ifdef __linux__
  long page_size = sysconf(_SC_PAGESIZE);

  if (page_size <= 0) return VAMP_STATUS_MEM_INFO_CALL_FAILED;

  *p_size = page_size;
  return VAMP_STATUS_SUCCESS;

  #else
    #error Platform is not supported.
  #endif
}



int32_t vampRamReserve(
  void **p_ptr_holder,
  size_t p_length,
  int32_t p_access,
  size_t *p_reserved
)
{
  VAMP_GUARD_POINTER(p_ptr_holder);

  VAMP_GUARD_ENUM(
    p_access,
    VAMP_RANGE_MEM_ACCESS_MIN,
    VAMP_RANGE_MEM_ACCESS_MAX
  );

  VAMP_GUARD_POINTER(p_reserved);

  #ifdef __linux__
  return vampLinuxRamReserve(
    p_ptr_holder,
    p_length,
    p_access,
    p_reserved
  );

  #else
    #error Platform is not supported.
  #endif
}


int32_t vampRamCommit(
  void *p_ptr,
  size_t p_length,
  int32_t p_protection,
  size_t *p_commited
)
{
  VAMP_GUARD_POINTER(p_ptr);
  VAMP_GUARD_POINTER(p_commited);
  VAMP_GUARD_ENUM(
    p_protection,
    VAMP_RANGE_MEM_PROT_MIN,
    VAMP_RANGE_MEM_PROT_MAX
  );

  #ifdef __linux__
  return vampLinuxRamCommit(p_ptr, p_length, p_protection, p_commited);
  #else
    #error Platform is not supported.
  #endif
}

int32_t vampRamUnCommit(
  void *p_ptr,
  size_t p_length
)
{
  VAMP_GUARD_POINTER(p_ptr);

  #ifdef __linux__
  return vampLinuxRamUnCommit(p_ptr, p_length);
  #else
    #error Platform is not supported.
  #endif
}

int32_t vampRamFree(
  void **p_ptr_holder,
  size_t p_length
)
{
  VAMP_GUARD_POINTER(p_ptr_holder);
  VAMP_GUARD_POINTER(*p_ptr_holder);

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
  int32_t p_access,
  size_t *p_reserved
)
{
  // Initialize the user's reserved value.
  *p_reserved = 0;

  int flags = MAP_ANONYMOUS;
  switch (p_access)
  {
    case VAMP_MEM_ACCESS_PRIVATE: flags = flags | MAP_PRIVATE; break;
    default: return VAMP_STATUS_ENUM_INVALID;
  }

  // Get the page size, and check that rounding does not wrap.
  long page_size;
  int pg_status = vampRamGetPageSize(&page_size);
  if (pg_status != VAMP_STATUS_SUCCESS) return pg_status;
  VAMPMEM_CHECK_LENGTH(p_length, page_size);

  // Round up to make sure the length is a multiple of PAGE SIZE.
  size_t reserved_length = vampRoundUpToPageSize(
    p_length,
    page_size
  );


  // Ask LINUX to create the virtual memory.
  *p_ptr_holder = mmap(
      NULL,
      reserved_length,
      PROT_NONE,
      flags,
      -1,
      0
  );

  // Failure.
  if (*p_ptr_holder == MAP_FAILED)
  {
    *p_ptr_holder = NULL;
    return VAMP_STATUS_MEM_RESERVE_FAILED;
  }

  // Set to actual reserved length.
  *p_reserved = reserved_length;

  return VAMP_STATUS_SUCCESS;
}

static int32_t vampLinuxRamCommit(
  void *p_ptr,
  size_t p_length,
  int32_t p_protection,
  size_t *p_commited
)
{
  // Initialize the user's commited size.
  *p_commited = 0;

  int prot_mask = PROT_NONE;
  switch (p_protection)
  {
    case VAMP_MEM_PROT_NONE       : prot_mask = PROT_NONE; break;
    case VAMP_MEM_PROT_EXECUTE    : prot_mask = PROT_EXEC; break;
    case VAMP_MEM_PROT_READ       : prot_mask = PROT_READ; break;
    case VAMP_MEM_PROT_READ_WRITE : prot_mask = PROT_READ | PROT_WRITE; break;
    default: return VAMP_STATUS_ENUM_INVALID;
  }

  // Get the page size, and check that rounding does not wrap.
  long page_size;
  int pg_status = vampRamGetPageSize(&page_size);
  if (pg_status != VAMP_STATUS_SUCCESS) return pg_status;
  VAMPMEM_CHECK_LENGTH(p_length, page_size);

  // Round the length, to make sure its a multiple of page_size.
  size_t rounded = vampRoundUpToPageSize(
    p_length,
    page_size
  );

  int status = mprotect(p_ptr, rounded, prot_mask);

  if (status != 0) return VAMP_STATUS_MEM_COMMIT_FAILED;

  *p_commited = rounded;

  return VAMP_STATUS_SUCCESS;
}

static int32_t vampLinuxRamUnCommit(
  void *p_ptr,
  size_t p_length
)
{
  // Get the page size, and check that rounding does not wrap.
  long page_size;
  int pg_status = vampRamGetPageSize(&page_size);
  if (pg_status != VAMP_STATUS_SUCCESS) return pg_status;
  VAMPMEM_CHECK_LENGTH(p_length, page_size);

  // Round the length, to make sure its a multiple of page_size.
  size_t rounded = vampRoundUpToPageSize(
    p_length,
    page_size
  );

  int adv_status = madvise(p_ptr, rounded, MADV_DONTNEED);
  int prot_status= mprotect(p_ptr, rounded, PROT_NONE);

  if (adv_status != 0 || prot_status != 0)
    return VAMP_STATUS_MEM_UNCOMMIT_FAILED;

  return VAMP_STATUS_SUCCESS;
}

static int32_t vampLinuxRamFree(
  void **p_ptr_holder,
  size_t p_length
)
{
  int status = munmap(*p_ptr_holder, p_length);

  if (status != 0) return VAMP_STATUS_MEM_FREE_FAILED;

  *p_ptr_holder = NULL;

  return VAMP_STATUS_SUCCESS;
}
#endif
