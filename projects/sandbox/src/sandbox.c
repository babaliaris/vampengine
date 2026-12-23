#include <vampengine/debug/vamp_logger.h>
#include <vampengine/debug/vamp_assert.h>
#include <stdio.h>

int main(void)
{
  int32_t init_status = vampLoggerInit(NULL);
  vampLoggerSetEnabledTags(VAMP_LOGGER_TAG_MEMORY);

  VAMP_LOGGER_TRACE(VAMP_LOGGER_TAG_GENERAL, "GENERAL");
  VAMP_LOGGER_TRACE(VAMP_LOGGER_TAG_MEMORY, "MEMORY");
  VAMP_ASSERT(1 == 2, "one is not equal to two");
  return init_status;
}

