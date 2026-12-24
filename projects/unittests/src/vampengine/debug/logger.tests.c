#include <vamptest/vamptest.h>
#include <vampengine/debug/vamp_logger.h>
#include <string.h>
#include <stdio.h>

/*
 * If the logger is not initialized, each function should return
 * VAMP_STATUS_NOT_INITIALIZED.
 */
VAMPTEST_TEST(vamp_logger, not_init, NULL, NULL)
{
  // Shutdown first to be sure.
  vampLoggerShutdown();

  VAMPTEST_ASSERT(
    vampLoggerSetLevel(VAMP_LOGGER_LEVEL_TRACE) == VAMP_STATUS_NOT_INITIALIZED
  );

  int32_t level;
  VAMPTEST_ASSERT(
    vampLoggerGetLevel(&level) == VAMP_STATUS_NOT_INITIALIZED
  );

  VAMPTEST_ASSERT(
    vampLoggerSetEnabledTags(VAMP_LOGGER_TAG_GENERAL) == VAMP_STATUS_NOT_INITIALIZED
  );

  VampLoggerTagType tags;
  VAMPTEST_ASSERT(
    vampLoggerGetEnabledTags(&tags) == VAMP_STATUS_NOT_INITIALIZED
  );

  VAMPTEST_ASSERT(
    vampLoggerTestingOn(1) == VAMP_STATUS_NOT_INITIALIZED
  );

  char buffer[VAMP_LOGGER_LINE_MAX];
  VAMPTEST_ASSERT(
    vampLoggerTestingGetLast(
      buffer,
      sizeof(buffer)
      ) == VAMP_STATUS_NOT_INITIALIZED
  );
}


/*
 * Test that the logger config function initializes the logger correctly.
 */
VAMPTEST_TEST(vamp_logger, cfg, NULL, NULL)
{
  VampLoggerCfg cfg;

  vampLoggerCfgInit(&cfg);

  VAMPTEST_ASSERT(cfg.vamp_struct_type_ == VAMP_STRUCT_TYPE_LOGGER_CFG);
  VAMPTEST_ASSERT(cfg.vamp_struct_version_ == VAMP_LOGGER_CFG_VERSION);
  VAMPTEST_ASSERT(cfg.m_enabled_tags == VAMP_LOGGER_TAG_ALL);
  VAMPTEST_ASSERT(cfg.m_level == VAMP_LOGGER_LEVEL_TRACE);
}

/*
 * Test setters and getters of the logger.
 */
VAMPTEST_TEST(vamp_logger, set_get, NULL, NULL)
{
  // Init logger with default configurations.
  int32_t init_status = vampLoggerInit(NULL);
  VAMPTEST_ASSERT(init_status == VAMP_STATUS_SUCCESS);
 
  VAMPTEST_ASSERT(
    vampLoggerSetLevel(VAMP_LOGGER_LEVEL_FATAL) == VAMP_STATUS_SUCCESS
  );

  int32_t level;
  VAMPTEST_ASSERT(
    (vampLoggerGetLevel(&level) == VAMP_STATUS_SUCCESS)
  );
  VAMPTEST_ASSERT(level == VAMP_LOGGER_LEVEL_FATAL);

  VAMPTEST_ASSERT(
    vampLoggerSetEnabledTags(VAMP_LOGGER_TAG_GENERAL) == VAMP_STATUS_SUCCESS
  );

  VampLoggerTagType tags;
  VAMPTEST_ASSERT(
    vampLoggerGetEnabledTags(&tags) == VAMP_STATUS_SUCCESS
  );
  VAMPTEST_ASSERT(tags == VAMP_LOGGER_TAG_GENERAL);

  VAMPTEST_ASSERT(
    vampLoggerTestingOn(1) == VAMP_STATUS_SUCCESS
  );
}



/*
 * Compares the last line logged in testing mode with p_expected.
 */
VAMPTEST_HELPER_FUNC(expectLastLine, const char *p_expected)
{
  char actual[VAMP_LOGGER_LINE_MAX];
  VAMPTEST_ASSERT(
    vampLoggerTestingGetLast(actual, sizeof(actual)) == VAMP_STATUS_SUCCESS
  );

  VAMPTEST_ASSERT(
    strcmp(actual, p_expected) == 0,
    "Got      '%s'\n    expected '%s'", actual, p_expected
  );
}


/*
 * Logs p_msg with p_tags through the macro, and checks the whole line.
 * p_tags_str is what the tags should print as, with its leading space
 * (" [MEMORY+1]"), or "" for no tags.
 */
VAMPTEST_HELPER_FUNC(
  formattingHelper,
  VampLoggerTagType p_tags,
  const char *p_tags_str,
  const char *p_msg
)
{
  // Make a log. FATAL exists in every build configuration.
  int line = __LINE__ + 1;
  VAMP_LOGGER_FATAL(p_tags, "%s", p_msg);

  char expected[VAMP_LOGGER_LINE_MAX];
  snprintf(
    expected,
    sizeof(expected),
    "[FATAL]%s 00:00:00 [%s:%s:%d] %s",
    p_tags_str, __FILE__, __func__, line, p_msg
  );

  VAMPTEST_HELPER_CALL(expectLastLine, expected);
}


/*
 * Each tag prints as [FIRST] or [FIRST+N], FIRST being the lowest set bit.
 */
VAMPTEST_TEST(vamp_logger, formatting, NULL, NULL)
{
  VAMPTEST_ASSERT(vampLoggerInit(NULL) == VAMP_STATUS_SUCCESS);
  VAMPTEST_ASSERT(vampLoggerTestingOn(1) == VAMP_STATUS_SUCCESS);

  VAMPTEST_HELPER_CALL(
    formattingHelper,
    VAMP_LOGGER_TAG_GENERAL,
    " [GENERAL]",
    "msg");

  VAMPTEST_HELPER_CALL(
    formattingHelper,
    VAMP_LOGGER_TAG_MEMORY,
    " [MEMORY]",
    "msg"
  );

  VAMPTEST_HELPER_CALL(
    formattingHelper,
    VAMP_LOGGER_TAG_EVENTS,
    " [EVENTS]",
    "msg"
  );

  VAMPTEST_HELPER_CALL(
    formattingHelper,
    VAMP_LOGGER_TAG_RENDERER,
    " [RENDERER]",
    "msg"
  );

  // No tags: nothing printed between the level and the time.
  VAMPTEST_HELPER_CALL(formattingHelper, 0, "", "msg");

  // Several tags: the lowest bit first, whatever the order in the code.
  VAMPTEST_HELPER_CALL(
    formattingHelper,
    VAMP_LOGGER_TAG_RENDERER | VAMP_LOGGER_TAG_MEMORY,
    " [MEMORY+1]",
    "msg"
  );

  // A bit without a name, such as one a client would use.
  VAMPTEST_HELPER_CALL(
    formattingHelper,
    (VampLoggerTagType)1 << 40,
    " [TAG]",
    "msg"
  );

  // Every bit, including bit 63.
  VAMPTEST_HELPER_CALL(
      formattingHelper,
      VAMP_LOGGER_TAG_ALL,
      " [GENERAL+63]",
      "msg"
  );
}


/*
 * Every level prints its own name. Calls vampLoggerLog directly, because
 * the level macros below ERROR are compiled out in some configurations.
 */
VAMPTEST_TEST(vamp_logger, level_names, NULL, NULL)
{
  VAMPTEST_ASSERT(vampLoggerInit(NULL) == VAMP_STATUS_SUCCESS);
  VAMPTEST_ASSERT(vampLoggerTestingOn(1) == VAMP_STATUS_SUCCESS);

  const struct
  {
    int32_t m_level;
    const char *m_expected;
  } cases[] =
  {
    { VAMP_LOGGER_LEVEL_TRACE, "[TRACE] 00:00:00 [f.c:fn:1] msg" },
    { VAMP_LOGGER_LEVEL_DEBUG, "[DEBUG] 00:00:00 [f.c:fn:1] msg" },
    { VAMP_LOGGER_LEVEL_INFO, "[INFO] 00:00:00 [f.c:fn:1] msg" },
    { VAMP_LOGGER_LEVEL_WARN, "[WARN] 00:00:00 [f.c:fn:1] msg" },
    { VAMP_LOGGER_LEVEL_ERROR, "[ERROR] 00:00:00 [f.c:fn:1] msg" },
    { VAMP_LOGGER_LEVEL_FATAL, "[FATAL] 00:00:00 [f.c:fn:1] msg" },
  };

  for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++)
  {
    vampLoggerLog(
      "f.c",
      "fn",
      1,
      cases[i].m_level,
      0,
      "msg"
    );
    VAMPTEST_HELPER_CALL(expectLastLine, cases[i].m_expected);
  }
}


/*
 * Logs below the level are dropped, logs at the level are kept.
 */
VAMPTEST_TEST(vamp_logger, filter_level, NULL, NULL)
{
  VAMPTEST_ASSERT(vampLoggerInit(NULL) == VAMP_STATUS_SUCCESS);
  VAMPTEST_ASSERT(vampLoggerSetLevel(VAMP_LOGGER_LEVEL_WARN) == VAMP_STATUS_SUCCESS);

  // Turning testing mode on clears the last line, so "" means not logged.
  VAMPTEST_ASSERT(vampLoggerTestingOn(1) == VAMP_STATUS_SUCCESS);

  vampLoggerLog(
    "f.c",
    "fn",
    1,
    VAMP_LOGGER_LEVEL_INFO,
    0,
    "below"
  );
  VAMPTEST_HELPER_CALL(expectLastLine, "");

  vampLoggerLog(
    "f.c",
    "fn",
    1,
    VAMP_LOGGER_LEVEL_WARN,
    0,
    "at"
  );
  VAMPTEST_HELPER_CALL(
    expectLastLine,
    "[WARN] 00:00:00 [f.c:fn:1] at"
  );

  vampLoggerLog(
    "f.c",
    "fn",
    1,
    VAMP_LOGGER_LEVEL_ERROR,
    0,
    "above"
  );
  VAMPTEST_HELPER_CALL(expectLastLine, "[ERROR] 00:00:00 [f.c:fn:1] above");
}


/*
 * A log is kept if any of its tags is enabled. Logs without tags are
 * always kept.
 */
VAMPTEST_TEST(vamp_logger, filter_tags, NULL, NULL)
{
  VAMPTEST_ASSERT(vampLoggerInit(NULL) == VAMP_STATUS_SUCCESS);
  VAMPTEST_ASSERT(vampLoggerTestingOn(1) == VAMP_STATUS_SUCCESS);

  VAMPTEST_ASSERT(
    vampLoggerSetEnabledTags(VAMP_LOGGER_TAG_MEMORY) == VAMP_STATUS_SUCCESS
  );

  // A tag that isn't enabled.
  vampLoggerLog(
    "f.c",
    "fn",
    1,
    VAMP_LOGGER_LEVEL_FATAL,
    VAMP_LOGGER_TAG_GENERAL,
    "x"
  );
  VAMPTEST_HELPER_CALL(expectLastLine, "");

  // Several tags, one of them enabled.
  vampLoggerLog(
    "f.c", "fn", 1, VAMP_LOGGER_LEVEL_FATAL,
    VAMP_LOGGER_TAG_GENERAL | VAMP_LOGGER_TAG_MEMORY, "x"
  );
  VAMPTEST_HELPER_CALL(expectLastLine, "[FATAL] [GENERAL+1] 00:00:00 [f.c:fn:1] x");

  // No tags.
  vampLoggerLog(
    "f.c",
    "fn",
    1,
    VAMP_LOGGER_LEVEL_FATAL,
    0,
    "x"
  );
  VAMPTEST_HELPER_CALL(expectLastLine, "[FATAL] 00:00:00 [f.c:fn:1] x");

  // No tags still pass when every tag is disabled.
  VAMPTEST_ASSERT(vampLoggerSetEnabledTags(0) == VAMP_STATUS_SUCCESS);
  VAMPTEST_ASSERT(vampLoggerTestingOn(1) == VAMP_STATUS_SUCCESS);
  vampLoggerLog(
    "f.c",
    "fn",
    1,
    VAMP_LOGGER_LEVEL_FATAL,
    0,
    "x"
  );
  VAMPTEST_HELPER_CALL(expectLastLine, "[FATAL] 00:00:00 [f.c:fn:1] x");
}


/*
 * A line longer than VAMP_LOGGER_LINE_MAX is cut and ends with "...".
 */
VAMPTEST_TEST(vamp_logger, truncation, NULL, NULL)
{
  VAMPTEST_ASSERT(vampLoggerInit(NULL) == VAMP_STATUS_SUCCESS);
  VAMPTEST_ASSERT(vampLoggerTestingOn(1) == VAMP_STATUS_SUCCESS);

  char msg[VAMP_LOGGER_LINE_MAX * 2];
  memset(msg, 'x', sizeof(msg) - 1);
  msg[sizeof(msg) - 1] = '\0';

  vampLoggerLog(
    "f.c",
    "fn",
    1,
    VAMP_LOGGER_LEVEL_FATAL,
    0,
    "%s", msg
  );

  char actual[VAMP_LOGGER_LINE_MAX];
  VAMPTEST_ASSERT(
    vampLoggerTestingGetLast(actual, sizeof(actual)) == VAMP_STATUS_SUCCESS
  );

  size_t length = strlen(actual);
  VAMPTEST_ASSERT(length == VAMP_LOGGER_LINE_MAX - 1, "length is %zu", length);
  VAMPTEST_ASSERT(
    strcmp(actual + length - 3, "...") == 0, "ends with '%s'", actual + length - 3
  );
}


/*
 * The assertion line has its own format, and no level or tags.
 */
VAMPTEST_TEST(vamp_logger, assert_log, NULL, NULL)
{
  VAMPTEST_ASSERT(vampLoggerInit(NULL) == VAMP_STATUS_SUCCESS);
  VAMPTEST_ASSERT(vampLoggerTestingOn(1) == VAMP_STATUS_SUCCESS);

  vampLoggerAssertLog(
    "f.c",
    "fn",
    1,
    "p != NULL",
    "p was %d", 0
  );
  VAMPTEST_HELPER_CALL(expectLastLine, "[ASSERT] [f.c:fn:1] p != NULL p was 0");
}

/*
 * Out-of-range levels must be rejected with
 * VAMP_STATUS_ENUM_INVALID and change nothing, both in
 * the config passed to Init and in SetLevel. The
 * boundaries themselves must be accepted.
 */
VAMPTEST_TEST(vamp_logger, bad_enums, NULL, NULL)
{
  vampLoggerShutdown();

  const int32_t bad_levels[] =
  {
    VAMP_LOGGER_LEVEL_TRACE - 1,
    VAMP_LOGGER_LEVEL_OFF + 1,
    0,
    -1
  };
  const size_t count =
    sizeof(bad_levels) / sizeof(bad_levels[0]);

  VampLoggerCfg cfg;
  vampLoggerCfgInit(&cfg);

  // Init rejects a bad level and stays uninitialized.
  for (size_t i = 0; i < count; i++)
  {
    cfg.m_level = bad_levels[i];
    VAMPTEST_ASSERT(
      vampLoggerInit(&cfg) == VAMP_STATUS_ENUM_INVALID
    );
    VAMPTEST_ASSERT(
      vampLoggerSetLevel(VAMP_LOGGER_LEVEL_INFO)
        == VAMP_STATUS_NOT_INITIALIZED
    );
  }

  // Init takes the level from the caller's config.
  cfg.m_level = VAMP_LOGGER_LEVEL_WARN;
  VAMPTEST_ASSERT(
    vampLoggerInit(&cfg) == VAMP_STATUS_SUCCESS
  );

  int32_t level;
  VAMPTEST_ASSERT(
    vampLoggerGetLevel(&level) == VAMP_STATUS_SUCCESS
  );
  VAMPTEST_ASSERT(level == VAMP_LOGGER_LEVEL_WARN);

  // SetLevel rejects a bad level and keeps the old one.
  for (size_t i = 0; i < count; i++)
  {
    VAMPTEST_ASSERT(
      vampLoggerSetLevel(bad_levels[i])
        == VAMP_STATUS_ENUM_INVALID
    );
    VAMPTEST_ASSERT(
      vampLoggerGetLevel(&level) == VAMP_STATUS_SUCCESS
    );
    VAMPTEST_ASSERT(level == VAMP_LOGGER_LEVEL_WARN);
  }

  // The first and last level are valid.
  VAMPTEST_ASSERT(
    vampLoggerSetLevel(VAMP_LOGGER_LEVEL_TRACE)
      == VAMP_STATUS_SUCCESS
  );
  VAMPTEST_ASSERT(
    vampLoggerSetLevel(VAMP_LOGGER_LEVEL_OFF)
      == VAMP_STATUS_SUCCESS
  );

  vampLoggerShutdown();
}

