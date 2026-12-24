#if !defined(_WIN32)
  #define _POSIX_C_SOURCE 200112L
#endif

#include <vampengine/core/vamp_guards_p.h>
#include <vampengine/debug/vamp_logger_p.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

// A log line being built. Each log appends its parts here with
// lineAppend(), then lineOutput() prints it in one write, or, in testing
// mode, copies it to g_vamp_logger_last_line. Lives on the stack of
// each log call, so building a line never touches shared state.
typedef struct VampLoggerLine
{
  char m_data[VAMP_LOGGER_LINE_MAX];
  size_t m_used;
  char m_truncated;
} VampLoggerLine;

static const char * levelEnumToStr(int32_t p_level);
static const char * levelEnumToColor(int32_t p_level);
static void currentTime(struct tm *p_time);
static void getTagsStr(VampLoggerTagType p_tags, char * const p_buffer, size_t p_size);

VAMP_VARIADIC_GUARD(2, 3)
static void lineAppend(VampLoggerLine *p_line, const char *p_format, ...);

static void lineAppendV(VampLoggerLine *p_line, const char *p_format, va_list p_args);
static void lineOutput(VampLoggerLine *p_line);
static const char *color(const char *p_code);

// Tag names, indexed by bit position. Bits without a name stay NULL.
// NOTE: REMEMBER TO UPDATE THIS ALONG WITH THE DEFINITIONS IN THE HEADER FILE
// THEY MUST BE IN THE SAME ORDER.
static const char *g_tag_names[VAMP_LOGGER_MAX_TAGS] =
{
  [0] = "GENERAL", [1] = "MEMORY", [2] = "EVENTS", [3] = "RENDERER"
};

static char g_vamp_logger_init_flag = 0;

// The state before vampLoggerInit and after vampLoggerShutdown.
// NOTE: DO NOT FORGET TO UPDATE BOTH TO MIRROR EACH OTHER WHEN MAKING CHANGES
// OR ADDING NEW MEMBERS. Also update vampLoggerInit(), VampLoggerCfg
// and vampLoggerCfgInit() if needed to pass new configurations.
static const VampLogger g_vamp_logger_defaults =
{
  .m_level = VAMP_LOGGER_LEVEL_TRACE,
  .m_enabled_tags = VAMP_LOGGER_TAG_ALL,
  .m_testing = 0,
};
static VampLogger g_vamp_logger_instance =
{
  .m_level = VAMP_LOGGER_LEVEL_TRACE,
  .m_enabled_tags = VAMP_LOGGER_TAG_ALL,
  .m_testing = 0
};

// The last line logged in testing mode.
static char g_vamp_logger_last_line[VAMP_LOGGER_LINE_MAX];

int32_t vampLoggerInit(VampLoggerCfg *p_cfg)
{
  // No configuration, create one with defaults.
  VampLoggerCfg cfg;
  if ( !p_cfg )
  {
    p_cfg = &cfg;
    vampLoggerCfgInit(p_cfg);
  }

  // Check the p_cfg structure.
  VAMP_GUARD_STRUCT(
    p_cfg,
    VAMP_STRUCT_TYPE_LOGGER_CFG,
    VAMP_LOGGER_CFG_VERSION,
    VAMP_LOGGER_CFG_VERSION_MIN
  );

  // Check the range of the level enum.
  VAMP_GUARD_ENUM(
    p_cfg->m_level,
    VAMP_RANGE_LOGGER_LEVEL_MIN,
    VAMP_RANGE_LOGGER_LEVEL_MAX
  );


  //Initialize the global logger instance.
  g_vamp_logger_instance.m_level = p_cfg->m_level;
  g_vamp_logger_instance.m_enabled_tags = p_cfg->m_enabled_tags;
  g_vamp_logger_init_flag = 1;

  // Enable coloring console in Windows.
  #if defined(_WIN32)
  HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
  DWORD mode = 0;

  if (GetConsoleMode(console, &mode))
    SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
  #endif


  return VAMP_STATUS_SUCCESS;
}

void vampLoggerShutdown(void)
{
  g_vamp_logger_instance = g_vamp_logger_defaults;
  g_vamp_logger_last_line[0] = '\0';
  g_vamp_logger_init_flag = 0;
}


int32_t vampLoggerSetLevel(int32_t p_level)
{
  if ( !g_vamp_logger_init_flag ) return VAMP_STATUS_NOT_INITIALIZED;

  // Check the range of the level enum.
  VAMP_GUARD_ENUM(
    p_level,
    VAMP_RANGE_LOGGER_LEVEL_MIN,
    VAMP_RANGE_LOGGER_LEVEL_MAX
  );

  g_vamp_logger_instance.m_level = p_level;

  return VAMP_STATUS_SUCCESS;
}

int32_t vampLoggerGetLevel(int32_t *p_level)
{
  if ( !g_vamp_logger_init_flag ) return VAMP_STATUS_NOT_INITIALIZED;
  if ( !p_level ) return VAMP_STATUS_POINTER_INVALID;

  *p_level = g_vamp_logger_instance.m_level;

  return VAMP_STATUS_SUCCESS;
}

int32_t vampLoggerSetEnabledTags(VampLoggerTagType p_tags)
{
  if ( !g_vamp_logger_init_flag ) return VAMP_STATUS_NOT_INITIALIZED;

  g_vamp_logger_instance.m_enabled_tags = p_tags;

  return VAMP_STATUS_SUCCESS;
}

int32_t vampLoggerGetEnabledTags(VampLoggerTagType *p_tags)
{
  if ( !g_vamp_logger_init_flag ) return VAMP_STATUS_NOT_INITIALIZED;
  if ( !p_tags ) return VAMP_STATUS_POINTER_INVALID;

  *p_tags = g_vamp_logger_instance.m_enabled_tags;

  return VAMP_STATUS_SUCCESS;
}

int32_t vampLoggerTestingOn(char p_enable)
{
  if ( !g_vamp_logger_init_flag ) return VAMP_STATUS_NOT_INITIALIZED;

  g_vamp_logger_instance.m_testing = p_enable;
  g_vamp_logger_last_line[0] = '\0';

  return VAMP_STATUS_SUCCESS;
}

int32_t vampLoggerTestingGetLast(char *p_buffer, size_t p_size)
{
  if ( !g_vamp_logger_init_flag ) return VAMP_STATUS_NOT_INITIALIZED;
  if ( !p_buffer ) return VAMP_STATUS_POINTER_INVALID;
  if ( p_size < VAMP_LOGGER_LINE_MAX) return VAMP_STATUS_BUFFER_TOO_SMALL;

  snprintf(p_buffer, p_size, "%s", g_vamp_logger_last_line);

  return VAMP_STATUS_SUCCESS;
}

void vampLoggerLog(
  const char *p_file,
  const char *p_func,
  int p_line,
  int32_t p_level,
  VampLoggerTagType p_tags,
  const char *p_format,
  ...
)
{
  // Filter by level.
  if (p_level < g_vamp_logger_instance.m_level) return;

  // Filter by tags.
  if ( p_tags && !(p_tags & g_vamp_logger_instance.m_enabled_tags) ) return;

  // Testing mode uses a fixed time, so tests can compare whole lines.
  struct tm now = {0};
  if ( !g_vamp_logger_instance.m_testing ) currentTime(&now);

  char tags[VAMP_LOGGER_MAX_TAGS];
  getTagsStr(p_tags, tags, sizeof(tags));

  VampLoggerLine line;
  line.m_used = 0;
  line.m_truncated = 0;

  lineAppend(
    &line,
    "%s[%s]%s%s %s%02d:%02d:%02d%s %s[%s:%s:%d]%s %s",
    color(levelEnumToColor(p_level)), levelEnumToStr(p_level),
    color(VAMP_LOGGER_COLOR_RESET), tags,
    color(VAMP_LOGGER_COLOR_WHITE), now.tm_hour, now.tm_min, now.tm_sec,
    color(VAMP_LOGGER_COLOR_RESET),
    color(VAMP_LOGGER_COLOR_BLUE), p_file, p_func, p_line,
    color(VAMP_LOGGER_COLOR_RESET),
    color(VAMP_LOGGER_COLOR_CYAN)
  );

  va_list args;
  va_start(args, p_format);
  lineAppendV(&line, p_format, args);
  va_end(args);

  lineOutput(&line);
}


void vampLoggerAssertLog(
  const char *p_file,
  const char *p_func,
  int p_line,
  const char *p_cond,
  const char *p_format,
  ...
)
{
  VampLoggerLine line;
  line.m_used = 0;
  line.m_truncated = 0;

  lineAppend(
    &line,
    "%s[ASSERT]%s %s[%s:%s:%d]%s %s%s%s %s",
    color(VAMP_LOGGER_COLOR_PURPLE), color(VAMP_LOGGER_COLOR_RESET),
    color(VAMP_LOGGER_COLOR_BLUE), p_file, p_func, p_line,
    color(VAMP_LOGGER_COLOR_RESET),
    color(VAMP_LOGGER_COLOR_RED), p_cond, color(VAMP_LOGGER_COLOR_RESET),
    color(VAMP_LOGGER_COLOR_CYAN)
  );

  va_list args;
  va_start(args, p_format);
  lineAppendV(&line, p_format, args);
  va_end(args);

  lineOutput(&line);
}


static const char * levelEnumToStr(int32_t p_level)
{
  switch (p_level)
  {
    case VAMP_LOGGER_LEVEL_OFF: return VAMP_LOGGER_LEVEL_STR_OFF;
    case VAMP_LOGGER_LEVEL_TRACE: return VAMP_LOGGER_LEVEL_STR_TRACE;
    case VAMP_LOGGER_LEVEL_DEBUG: return VAMP_LOGGER_LEVEL_STR_DEBUG;
    case VAMP_LOGGER_LEVEL_INFO: return VAMP_LOGGER_LEVEL_STR_INFO;
    case VAMP_LOGGER_LEVEL_WARN: return VAMP_LOGGER_LEVEL_STR_WARN;
    case VAMP_LOGGER_LEVEL_ERROR: return VAMP_LOGGER_LEVEL_STR_ERROR;
    case VAMP_LOGGER_LEVEL_FATAL: return VAMP_LOGGER_LEVEL_STR_FATAL;
  }

  return "?";
}


static const char * levelEnumToColor(int32_t p_level)
{
  switch (p_level)
  {
    case VAMP_LOGGER_LEVEL_OFF: return VAMP_LOGGER_COLOR_RESET;
    case VAMP_LOGGER_LEVEL_TRACE: return VAMP_LOGGER_COLOR_GREY;
    case VAMP_LOGGER_LEVEL_DEBUG: return VAMP_LOGGER_COLOR_WHITE;
    case VAMP_LOGGER_LEVEL_INFO: return VAMP_LOGGER_COLOR_GREEN;
    case VAMP_LOGGER_LEVEL_WARN: return VAMP_LOGGER_COLOR_YELLOW;
    case VAMP_LOGGER_LEVEL_ERROR: return VAMP_LOGGER_COLOR_RED;
    case VAMP_LOGGER_LEVEL_FATAL: return VAMP_LOGGER_COLOR_PURPLE;
  }

  return VAMP_LOGGER_COLOR_RESET;
}


// The local time, without the shared buffer of localtime(), so it's thread-safe.
static void currentTime(struct tm * const p_time)
{
  time_t seconds = time(NULL);

#if defined(_WIN32)
  localtime_s(p_time, &seconds);
#else
  localtime_r(&seconds, p_time);
#endif
}


// Writes " [FIRST]" or " [FIRST+N]" to p_buffer, or "" for no tags.
// FIRST is the lowest set bit, N is how many other bits are set.
static void getTagsStr(VampLoggerTagType p_tags, char * const p_buffer, size_t p_size)
{
  int count = 0;
  const char *first = NULL;

  for (int bit = 0; bit < VAMP_LOGGER_MAX_TAGS; bit++)
  {
    if ( !(p_tags & ((VampLoggerTagType)1 << bit)) ) continue;

    count++;
    if ( !first ) first = g_tag_names[bit];
  }

  // The lowest bit has no name, such as one reserved for the client.
  if ( !first ) first = "TAG";

  if (count == 0)
    p_buffer[0] = '\0';

  else if (count == 1)
    snprintf(p_buffer, p_size, " [%s]", first);

  else
    snprintf(p_buffer, p_size, " [%s+%d]", first, count - 1);
}

// No colors in testing mode, so tests can compare plain text.
static const char *color(const char * const p_code)
{
  return g_vamp_logger_instance.m_testing ? "" : p_code;
}


static void lineAppend(VampLoggerLine * const p_line, const char * const p_format, ...)
{
  va_list args;
  va_start(args, p_format);
  lineAppendV(p_line, p_format, args);
  va_end(args);
}


// Appends to the line. Never writes past the end: text that doesn't fit is
// cut off and the line is marked as truncated.
static void lineAppendV(
  VampLoggerLine * const p_line,
  const char * const p_format,
  va_list p_args
)
{
  if (p_line->m_truncated) return;

  size_t space = sizeof(p_line->m_data) - p_line->m_used;
  int written = vsnprintf(
    p_line->m_data + p_line->m_used,
    space,
    p_format,
    p_args
  );

  // An encoding error: keep the line as it was.
  if (written < 0)
  {
    p_line->m_data[p_line->m_used] = '\0';
    return;
  }

  // vsnprintf returns the full length, even when it didn't fit.
  if ((size_t)written >= space)
  {
    p_line->m_used = sizeof(p_line->m_data) - 1;
    p_line->m_truncated = 1;
    return;
  }

  p_line->m_used += (size_t)written;
}


// Prints the line, or keeps it for tests in testing mode.
static void lineOutput(VampLoggerLine * const p_line)
{
  // Mark a cut line with "..." (the last 3 characters before '\0').
  if (p_line->m_truncated)
    memcpy(p_line->m_data + sizeof(p_line->m_data) - 4, "...", 3);

  if (g_vamp_logger_instance.m_testing)
  {
    memcpy(g_vamp_logger_last_line, p_line->m_data, p_line->m_used + 1);
    return;
  }

  // One write per line, so lines from different threads don't mix later on.
  // The color reset is added here, so even a cut line ends it.
  printf("%s" VAMP_LOGGER_COLOR_RESET "\n", p_line->m_data);

  // If the program crashes, this line must already be visible.
  fflush(stdout);
}
