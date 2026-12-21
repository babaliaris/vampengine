#pragma once
#include "vamptest.private.h"
#include <inttypes.h>
#include <stdarg.h>
#include <stdio.h>

#if defined(_WIN32)
  #define WIN32_LEAN_AND_MEAN
  #include <windows.h>
#endif

#define VAMPTEST_COLOR_RED   "\x1b[31m"
#define VAMPTEST_COLOR_GREEN "\x1b[32m"
#define VAMPTEST_COLOR_CYAN  "\x1b[36m"
#define VAMPTEST_COLOR_RESET "\x1b[0m"

// Windows consoles may need ANSI colors to be enabled first.
static inline void vamptestPrintInit(void)
{
#if defined(_WIN32)
  HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
  DWORD mode = 0;

  if (GetConsoleMode(console, &mode))
    SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

static inline void vamptestPrintRun(const VamptestNode *p_node)
{
  printf(
    VAMPTEST_COLOR_CYAN "[ RUN  ]" VAMPTEST_COLOR_RESET " %s.%s\n",
    p_node->m_suite_name, p_node->m_test_name
  );

  // If the test crashes, this line must already be visible.
  fflush(stdout);
}

static inline void vamptestPrintPass(const VamptestNode *p_node)
{
  printf(
    VAMPTEST_COLOR_GREEN "[ PASS ]" VAMPTEST_COLOR_RESET " %s.%s\n",
    p_node->m_suite_name, p_node->m_test_name
  );
}

static inline void vamptestPrintFail(const VamptestNode *p_node)
{
  printf(
    VAMPTEST_COLOR_RED "[ FAIL ]" VAMPTEST_COLOR_RESET " %s.%s\n",
    p_node->m_suite_name, p_node->m_test_name
  );
}

static inline void vamptestPrintAssert(
  const char *p_file,
  int line,
  const char *p_cond,
  const char *p_format,
  va_list args
)
{
  printf(
    "  %s:%d: " VAMPTEST_COLOR_RED "assertion failed:" VAMPTEST_COLOR_RESET " %s\n",
    p_file, line, p_cond
  );

  // The macro always passes " " first, so anything after it is the user's message.
  if (p_format[1] != '\0')
  {
    printf("   ");
    vprintf(p_format, args);
    printf("\n");
  }

  fflush(stdout);}

static inline void vamptestPrintSummary(const VamptestApp *p_app)
{
  printf(
    "\n" VAMPTEST_COLOR_CYAN "%" PRIu32 "/%" PRIu32 " run" VAMPTEST_COLOR_RESET
    ", " VAMPTEST_COLOR_GREEN "%" PRIu32 " passed" VAMPTEST_COLOR_RESET
    ", %s%" PRIu32 " failed" VAMPTEST_COLOR_RESET "\n",
    p_app->m_total_run,
    p_app->m_total_tests,
    p_app->m_total_passed,
    p_app->m_total_failed > 0 ? VAMPTEST_COLOR_RED : "",
    p_app->m_total_failed
  );
}

