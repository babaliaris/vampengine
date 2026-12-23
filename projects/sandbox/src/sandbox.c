#include <vampengine/debug/vamp_logger.h>
#include <vampengine/debug/vamp_assert.h>
#include <stdio.h>

int main(void)
{
  int32_t init_status = vampLoggerInit(NULL);

  VAMP_LOGGER_TRACE_COND(VAMP_LOGGER_TAG_GENERAL, 1 == 2, "This should not log");
  VAMP_LOGGER_TRACE_COND(VAMP_LOGGER_TAG_GENERAL, 1==1, "1==1");
  return init_status;
}

