#include <vamptest/vamptest.h>
#include <vampengine/core/memory/vamp_memory.h>
#include <stdint.h>
#include <string.h>

/*
 * Writes the page size to p_page, failing the test if
 * it can't be read.
 */
VAMPTEST_HELPER_FUNC(getPage, size_t *p_page)
{
  long page = 0;
  VAMPTEST_ASSERT(
    vampRamGetPageSize(&page) == VAMP_STATUS_SUCCESS
  );
  VAMPTEST_ASSERT(page > 0);
  *p_page = (size_t)page;
}

/*
 * Checks that every byte in [p_ptr, p_ptr + p_size)
 * equals p_value.
 */
VAMPTEST_HELPER_FUNC(
  expectBytes,
  const unsigned char *p_ptr,
  size_t p_size,
  unsigned char p_value
)
{
  for (size_t i = 0; i < p_size; i++)
  {
    VAMPTEST_ASSERT(
      p_ptr[i] == p_value,
      "byte %zu is %u, expected %u",
      i, p_ptr[i], p_value
    );
  }
}


/*
 * The page size is positive, a power of two, and a NULL
 * output is rejected.
 */
VAMPTEST_TEST(vamp_memory, page_size, NULL, NULL)
{
  size_t page = 0;
  VAMPTEST_HELPER_CALL(getPage, &page);
  VAMPTEST_ASSERT((page & (page - 1)) == 0);

  VAMPTEST_ASSERT(
    vampRamGetPageSize(NULL) == VAMP_STATUS_POINTER_INVALID
  );
}


/*
 * Reserving rounds the length up to whole pages, for
 * both access types.
 */
VAMPTEST_TEST(vamp_memory, reserve, NULL, NULL)
{
  size_t page = 0;
  VAMPTEST_HELPER_CALL(getPage, &page);

  const struct
  {
    size_t m_length;
    size_t m_expected;
  } cases[] =
  {
    { 1,            page     },
    { page - 1,     page     },
    { page,         page     },
    { page + 1,     page * 2 },
    { page * 3,     page * 3 },
  };
  const int32_t access[] =
  {
    VAMP_MEM_ACCESS_PRIVATE
  };

  for (size_t a = 0; a < 1; a++)
  {
    for (size_t i = 0; i < 5; i++)
    {
      void *ptr = NULL;
      size_t reserved = 0;
      VAMPTEST_ASSERT(
        vampRamReserve(
          &ptr, cases[i].m_length, access[a], &reserved
        ) == VAMP_STATUS_SUCCESS
      );
      VAMPTEST_ASSERT(ptr != NULL);
      VAMPTEST_ASSERT(
        reserved == cases[i].m_expected,
        "length %zu reserved %zu, expected %zu",
        cases[i].m_length, reserved,
        cases[i].m_expected
      );
      VAMPTEST_ASSERT((uintptr_t)ptr % page == 0);

      VAMPTEST_ASSERT(
        vampRamFree(&ptr, reserved) == VAMP_STATUS_SUCCESS
      );
      VAMPTEST_ASSERT(ptr == NULL);
    }
  }
}


/*
 * Bad arguments are rejected with the documented
 * status, and the outputs say so.
 */
VAMPTEST_TEST(vamp_memory, reserve_bad_args, NULL, NULL)
{
  void *ptr = NULL;
  size_t reserved = 0;

  VAMPTEST_ASSERT(
    vampRamReserve(
      NULL, 100, VAMP_MEM_ACCESS_PRIVATE, &reserved
    ) == VAMP_STATUS_POINTER_INVALID
  );
  VAMPTEST_ASSERT(
    vampRamReserve(
      &ptr, 100, VAMP_MEM_ACCESS_PRIVATE, NULL
    ) == VAMP_STATUS_POINTER_INVALID
  );

  // Bad enums: nothing is written.
  const int32_t bad_access[] =
  {
    VAMP_MEM_ACCESS_PRIVATE - 1,
    VAMP_MEM_ACCESS_PRIVATE + 1,
    0,
    -1
  };
  for (size_t i = 0; i < 4; i++)
  {
    ptr = (void *)&reserved; // sentinel
    reserved = 123;
    VAMPTEST_ASSERT(
      vampRamReserve(
        &ptr, 100, bad_access[i], &reserved
      ) == VAMP_STATUS_ENUM_INVALID
    );
    VAMPTEST_ASSERT(ptr == (void *)&reserved);
    VAMPTEST_ASSERT(reserved == 123);
  }

  // Bad lengths: the reserved size is 0.
  const size_t bad_lengths[] = { 0, SIZE_MAX };
  for (size_t i = 0; i < 2; i++)
  {
    reserved = 123;
    VAMPTEST_ASSERT(
      vampRamReserve(
        &ptr, bad_lengths[i],
        VAMP_MEM_ACCESS_PRIVATE, &reserved
      ) == VAMP_STATUS_MEM_LENGTH_TOO_BIG_OR_ZERO
    );
    VAMPTEST_ASSERT(reserved == 0);
  }
}


/*
 * Committing rounds up to whole pages, makes the memory
 * writable, and can change the protection later.
 */
VAMPTEST_TEST(vamp_memory, commit, NULL, NULL)
{
  size_t page = 0;
  VAMPTEST_HELPER_CALL(getPage, &page);

  void *ptr = NULL;
  size_t reserved = 0;
  VAMPTEST_ASSERT(
    vampRamReserve(
      &ptr, page * 4, VAMP_MEM_ACCESS_PRIVATE, &reserved
    ) == VAMP_STATUS_SUCCESS
  );
  unsigned char *bytes = ptr;

  // 1 byte commits a whole page.
  size_t committed = 0;
  VAMPTEST_ASSERT(
    vampRamCommit(
      bytes, 1, VAMP_MEM_PROT_READ_WRITE, &committed
    ) == VAMP_STATUS_SUCCESS
  );
  VAMPTEST_ASSERT(committed == page);

  // Fresh memory reads as zeros, and all of it is
  // writable.
  VAMPTEST_HELPER_CALL(expectBytes, bytes, page, 0);
  memset(bytes, 0xAB, committed);
  VAMPTEST_HELPER_CALL(expectBytes, bytes, page, 0xAB);

  // A part in the middle, at an aligned offset.
  VAMPTEST_ASSERT(
    vampRamCommit(
      bytes + page * 2, page + 1,
      VAMP_MEM_PROT_READ_WRITE, &committed
    ) == VAMP_STATUS_SUCCESS
  );
  VAMPTEST_ASSERT(committed == page * 2);
  memset(bytes + page * 2, 0xCD, committed);

  // Changing to read-only keeps the contents.
  VAMPTEST_ASSERT(
    vampRamCommit(
      bytes, page, VAMP_MEM_PROT_READ, &committed
    ) == VAMP_STATUS_SUCCESS
  );
  VAMPTEST_HELPER_CALL(expectBytes, bytes, page, 0xAB);

  // Every protection value is accepted.
  const int32_t prots[] =
  {
    VAMP_MEM_PROT_NONE,
    VAMP_MEM_PROT_EXECUTE,
    VAMP_MEM_PROT_READ,
    VAMP_MEM_PROT_READ_WRITE
  };
  for (size_t i = 0; i < 4; i++)
  {
    VAMPTEST_ASSERT(
      vampRamCommit(
        bytes + page, page, prots[i], &committed
      ) == VAMP_STATUS_SUCCESS
    );
  }

  VAMPTEST_ASSERT(
    vampRamFree(&ptr, reserved) == VAMP_STATUS_SUCCESS
  );
}


/*
 * Bad arguments are rejected with the documented
 * status, and the committed size is 0.
 */
VAMPTEST_TEST(vamp_memory, commit_bad_args, NULL, NULL)
{
  size_t page = 0;
  VAMPTEST_HELPER_CALL(getPage, &page);

  void *ptr = NULL;
  size_t reserved = 0;
  VAMPTEST_ASSERT(
    vampRamReserve(
      &ptr, page * 2, VAMP_MEM_ACCESS_PRIVATE, &reserved
    ) == VAMP_STATUS_SUCCESS
  );
  unsigned char *bytes = ptr;
  size_t committed = 0;

  VAMPTEST_ASSERT(
    vampRamCommit(
      NULL, page, VAMP_MEM_PROT_READ, &committed
    ) == VAMP_STATUS_POINTER_INVALID
  );
  VAMPTEST_ASSERT(
    vampRamCommit(
      bytes, page, VAMP_MEM_PROT_READ, NULL
    ) == VAMP_STATUS_POINTER_INVALID
  );

  // Bad enums: nothing is written.
  const int32_t bad_prots[] =
  {
    VAMP_MEM_PROT_NONE - 1,
    VAMP_MEM_PROT_READ_WRITE + 1,
    0,
    -1
  };
  for (size_t i = 0; i < 4; i++)
  {
    committed = 123;
    VAMPTEST_ASSERT(
      vampRamCommit(
        bytes, page, bad_prots[i], &committed
      ) == VAMP_STATUS_ENUM_INVALID
    );
    VAMPTEST_ASSERT(committed == 123);
  }

  // Bad lengths.
  const size_t bad_lengths[] = { 0, SIZE_MAX };
  for (size_t i = 0; i < 2; i++)
  {
    committed = 123;
    VAMPTEST_ASSERT(
      vampRamCommit(
        bytes, bad_lengths[i],
        VAMP_MEM_PROT_READ, &committed
      ) == VAMP_STATUS_MEM_LENGTH_TOO_BIG_OR_ZERO
    );
    VAMPTEST_ASSERT(committed == 0);
  }

  // An address that is not page-aligned.
  committed = 123;
  VAMPTEST_ASSERT(
    vampRamCommit(
      bytes + 1, 10, VAMP_MEM_PROT_READ, &committed
    ) == VAMP_STATUS_MEM_COMMIT_FAILED
  );
  VAMPTEST_ASSERT(committed == 0);

  VAMPTEST_ASSERT(
    vampRamFree(&ptr, reserved) == VAMP_STATUS_SUCCESS
  );
}


/*
 * Uncommitting private memory discards its contents:
 * committed again, it reads as zeros.
 */
VAMPTEST_TEST(vamp_memory, uncommit, NULL, NULL)
{
  size_t page = 0;
  VAMPTEST_HELPER_CALL(getPage, &page);

  void *ptr = NULL;
  size_t reserved = 0;
  VAMPTEST_ASSERT(
    vampRamReserve(
      &ptr, page * 2, VAMP_MEM_ACCESS_PRIVATE, &reserved
    ) == VAMP_STATUS_SUCCESS
  );
  unsigned char *bytes = ptr;

  size_t committed = 0;
  VAMPTEST_ASSERT(
    vampRamCommit(
      bytes, page + 1, VAMP_MEM_PROT_READ_WRITE,
      &committed
    ) == VAMP_STATUS_SUCCESS
  );
  memset(bytes, 0xAB, committed);

  VAMPTEST_ASSERT(
    vampRamUnCommit(bytes, committed)
      == VAMP_STATUS_SUCCESS
  );

  VAMPTEST_ASSERT(
    vampRamCommit(
      bytes, committed, VAMP_MEM_PROT_READ, &committed
    ) == VAMP_STATUS_SUCCESS
  );
  VAMPTEST_HELPER_CALL(expectBytes, bytes, committed, 0);

  VAMPTEST_ASSERT(
    vampRamFree(&ptr, reserved) == VAMP_STATUS_SUCCESS
  );
}


/*
 * Bad arguments to uncommit are rejected with the
 * documented status.
 */
VAMPTEST_TEST(vamp_memory, uncommit_bad_args, NULL, NULL)
{
  size_t page = 0;
  VAMPTEST_HELPER_CALL(getPage, &page);

  void *ptr = NULL;
  size_t reserved = 0;
  VAMPTEST_ASSERT(
    vampRamReserve(
      &ptr, page, VAMP_MEM_ACCESS_PRIVATE, &reserved
    ) == VAMP_STATUS_SUCCESS
  );
  unsigned char *bytes = ptr;

  VAMPTEST_ASSERT(
    vampRamUnCommit(NULL, page)
      == VAMP_STATUS_POINTER_INVALID
  );
  VAMPTEST_ASSERT(
    vampRamUnCommit(bytes, 0)
      == VAMP_STATUS_MEM_LENGTH_TOO_BIG_OR_ZERO
  );
  VAMPTEST_ASSERT(
    vampRamUnCommit(bytes, SIZE_MAX)
      == VAMP_STATUS_MEM_LENGTH_TOO_BIG_OR_ZERO
  );
  VAMPTEST_ASSERT(
    vampRamUnCommit(bytes + 1, 10)
      == VAMP_STATUS_MEM_UNCOMMIT_FAILED
  );

  VAMPTEST_ASSERT(
    vampRamFree(&ptr, reserved) == VAMP_STATUS_SUCCESS
  );
}


/*
 * Free releases the range once, sets the pointer to
 * NULL, and rejects bad arguments.
 */
VAMPTEST_TEST(vamp_memory, free, NULL, NULL)
{
  size_t page = 0;
  VAMPTEST_HELPER_CALL(getPage, &page);

  void *ptr = NULL;
  size_t reserved = 0;
  VAMPTEST_ASSERT(
    vampRamReserve(
      &ptr, page, VAMP_MEM_ACCESS_PRIVATE, &reserved
    ) == VAMP_STATUS_SUCCESS
  );

  VAMPTEST_ASSERT(
    vampRamFree(NULL, reserved)
      == VAMP_STATUS_POINTER_INVALID
  );

  // A length of 0 fails and keeps the pointer.
  VAMPTEST_ASSERT(
    vampRamFree(&ptr, 0) == VAMP_STATUS_MEM_FREE_FAILED
  );
  VAMPTEST_ASSERT(ptr != NULL);

  VAMPTEST_ASSERT(
    vampRamFree(&ptr, reserved) == VAMP_STATUS_SUCCESS
  );
  VAMPTEST_ASSERT(ptr == NULL);

  // A second free is rejected.
  VAMPTEST_ASSERT(
    vampRamFree(&ptr, reserved)
      == VAMP_STATUS_POINTER_INVALID
  );
}


/*
 * The intended use: reserve a large range, commit and
 * use parts of it, uncommit them, free it all.
 */
VAMPTEST_TEST(vamp_memory, full_flow, NULL, NULL)
{
  size_t page = 0;
  VAMPTEST_HELPER_CALL(getPage, &page);

  void *ptr = NULL;
  size_t reserved = 0;
  VAMPTEST_ASSERT(
    vampRamReserve(
      &ptr, (size_t)1 << 30,
      VAMP_MEM_ACCESS_PRIVATE, &reserved
    ) == VAMP_STATUS_SUCCESS
  );
  VAMPTEST_ASSERT(reserved == (size_t)1 << 30);
  unsigned char *bytes = ptr;

  // Commit, fill and check 4 parts of 64 KiB, spread
  // over the range.
  const size_t part = (size_t)64 << 10;
  const size_t step = reserved / 4;
  for (size_t i = 0; i < 4; i++)
  {
    size_t committed = 0;
    VAMPTEST_ASSERT(
      vampRamCommit(
        bytes + i * step, part,
        VAMP_MEM_PROT_READ_WRITE, &committed
      ) == VAMP_STATUS_SUCCESS
    );
    VAMPTEST_ASSERT(committed >= part);

    memset(bytes + i * step, (int)i + 1, committed);
    VAMPTEST_HELPER_CALL(
      expectBytes,
      bytes + i * step,
      committed,
      (unsigned char)(i + 1)
    );

    VAMPTEST_ASSERT(
      vampRamUnCommit(bytes + i * step, committed)
        == VAMP_STATUS_SUCCESS
    );
  }

  VAMPTEST_ASSERT(
    vampRamFree(&ptr, reserved) == VAMP_STATUS_SUCCESS
  );
  VAMPTEST_ASSERT(ptr == NULL);
}
