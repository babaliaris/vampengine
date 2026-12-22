#include <vampengine/debug/vamp_logger.h>
#include <stdio.h>

int main(void)
{
  int32_t init_status = vampLoggerInit(NULL);
  vampLoggerSetEnabledTags(VAMP_LOGGER_TAG_MEMORY);

  VAMP_LOGGER_TRACE(VAMP_LOGGER_TAG_GENERAL, "GENERAL");
  VAMP_LOGGER_TRACE(VAMP_LOGGER_TAG_MEMORY, "MEMORY");
  return init_status;
}

