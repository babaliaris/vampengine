#pragma once
#include <vampengine/core/vamp_api.h>
#include <vampengine/core/vamp_literals.h>

/**
 * @file vamp_memory.h
 * @author Nikolaos Bampaliaris
 * @brief Virtual memory straight from the OS.
 *
 * The usual flow:
 * 1. vampRamReserve: reserve address space. Costs no
 *    RAM, and the memory can't be accessed yet.
 * 2. vampRamCommit: make a part of it usable.
 * 3. vampRamUnCommit: give that part's RAM back, while
 *    keeping the address range reserved.
 * 4. vampRamFree: release the whole reservation.
 *
 * All lengths are rounded up to whole pages. Addresses
 * passed to commit, uncommit and free must be
 * page-aligned: the reserved base plus a multiple of
 * the page size (see vampRamGetPageSize).
 */

VAMP_C_BEGIN


/**
 * @brief Get the size of a memory page.
 *
 * The value never changes while the process runs, so
 * it can be asked once and stored.
 *
 * @param p_size Receives the page size in bytes. Set to
 *               0 on failure.
 *
 * @retval VAMP_STATUS_SUCCESS The size was written.
 * @retval VAMP_STATUS_POINTER_INVALID p_size is NULL.
 *         Nothing was written.
 * @retval VAMP_STATUS_MEM_INFO_CALL_FAILED The OS could
 *         not report the page size.
 */
VAMP_API VAMP_RETURN_GUARD
int32_t vampRamGetPageSize(long *p_size);


/**
 * @brief Reserve a range of virtual address space.
 *
 * The range costs no RAM and has no access at all:
 * touching it crashes (SIGSEGV on Linux) until a part
 * of it is committed with vampRamCommit.
 *
 * @param p_ptr_holder Receives the base address of the
 *                     range. Set to NULL if the OS
 *                     refuses the reservation.
 * @param p_length     Bytes wanted. Rounded up to whole
 *                     pages. Must not be 0.
 * @param p_access     VAMP_MEM_ACCESS_PRIVATE
 * @param p_reserved   Receives the real size reserved
 *                     (p_length rounded up). Set to 0 on
 *                     failure. Pass this exact value to
 *                     vampRamFree.
 *
 * @retval VAMP_STATUS_SUCCESS The range was reserved.
 * @retval VAMP_STATUS_POINTER_INVALID p_ptr_holder or
 *         p_reserved is NULL. Nothing was written.
 * @retval VAMP_STATUS_ENUM_INVALID p_access is not a
 *         VAMP_MEM_ACCESS_* value. Nothing was written.
 * @retval VAMP_STATUS_MEM_INFO_CALL_FAILED The page size
 *         could not be read.
 * @retval VAMP_STATUS_MEM_LENGTH_TOO_BIG_OR_ZERO p_length
 *         is 0, or too big to round up.
 * @retval VAMP_STATUS_MEM_RESERVE_FAILED The OS refused,
 *         e.g. out of address space.
 */
VAMP_API VAMP_RETURN_GUARD
int32_t vampRamReserve(
  void **p_ptr_holder,
  size_t p_length,
  int32_t p_access,
  size_t *p_reserved
);


/**
 * @brief Make a part of a reservation usable, with the
 *        given protection.
 *
 * Can also be called on a part that is already
 * committed, to change its protection. On Linux, RAM is
 * only assigned when a page is first touched.
 *
 * WARNING: the range must lie inside one reservation.
 * This is not checked: a range that runs past the end
 * may change the protection of an unrelated mapping.
 *
 * @param p_ptr        Start of the part. Must be
 *                     page-aligned.
 * @param p_length     Bytes to commit. Rounded up to
 *                     whole pages. Must not be 0.
 * @param p_protection A VAMP_MEM_PROT_* value.
 * @param p_commited   Receives the real size committed
 *                     (p_length rounded up). Set to 0 on
 *                     failure. Pass this exact value to
 *                     vampRamUnCommit.
 *
 * @retval VAMP_STATUS_SUCCESS The part is usable.
 * @retval VAMP_STATUS_POINTER_INVALID p_ptr or
 *         p_commited is NULL. Nothing was written.
 * @retval VAMP_STATUS_ENUM_INVALID p_protection is not a
 *         VAMP_MEM_PROT_* value. Nothing was written.
 * @retval VAMP_STATUS_MEM_INFO_CALL_FAILED The page size
 *         could not be read.
 * @retval VAMP_STATUS_MEM_LENGTH_TOO_BIG_OR_ZERO p_length
 *         is 0, or too big to round up.
 * @retval VAMP_STATUS_MEM_COMMIT_FAILED The OS refused,
 *         e.g. p_ptr is not page-aligned or the range is
 *         not reserved.
 */
VAMP_API
int32_t vampRamCommit(
  void *p_ptr,
  size_t p_length,
  int32_t p_protection,
  size_t *p_commited
);


/**
 * @brief Give the RAM of a committed part back to the
 *        OS, keeping the address range reserved.
 *
 * The part has no access again. For private memory the
 * contents are discarded: if the part is committed
 * again later, it reads as zeros.
 *
 *
 * WARNING: the range must lie inside one reservation.
 * This is not checked, as in vampRamCommit.
 *
 * @param p_ptr    Start of the part. Must be
 *                 page-aligned.
 * @param p_length Bytes to uncommit, usually the value
 *                 vampRamCommit returned. Rounded up to
 *                 whole pages. Must not be 0.
 *
 * @retval VAMP_STATUS_SUCCESS The RAM was given back.
 * @retval VAMP_STATUS_POINTER_INVALID p_ptr is NULL.
 * @retval VAMP_STATUS_MEM_INFO_CALL_FAILED The page size
 *         could not be read.
 * @retval VAMP_STATUS_MEM_LENGTH_TOO_BIG_OR_ZERO p_length
 *         is 0, or too big to round up.
 * @retval VAMP_STATUS_MEM_UNCOMMIT_FAILED The OS refused,
 *         e.g. p_ptr is not page-aligned. The contents
 *         may already be discarded.
 */
VAMP_API
int32_t vampRamUnCommit(
  void *p_ptr,
  size_t p_length
);


/**
 * @brief Release a whole reservation, including every
 *        part of it that is still committed.
 *
 * @param p_ptr_holder Points to the base address that
 *                     vampRamReserve returned. Set to
 *                     NULL on success, so a second call
 *                     fails instead of freeing again.
 * @param p_length     The size vampRamReserve returned
 *                     in p_reserved. A smaller value
 *                     leaves the rest of the range
 *                     reserved (a leak).
 *
 * @retval VAMP_STATUS_SUCCESS The range was released.
 * @retval VAMP_STATUS_POINTER_INVALID p_ptr_holder or
 *         *p_ptr_holder is NULL (e.g. already freed).
 * @retval VAMP_STATUS_MEM_FREE_FAILED The OS refused,
 *         e.g. the address is not page-aligned or
 *         p_length is 0.
 */
VAMP_API int32_t vampRamFree(
  void **p_ptr_holder,
  size_t p_length
);

VAMP_C_END

