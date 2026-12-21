#include <vamptest/vamptest.h>
#include <vamptest/vamptest.private.h>
#include <stdio.h>
#include <string.h>

int32_t vamptestCliParse(int argc, char **argv, VamptestCliResults * const p_results)
{
  if ( !argv || !p_results ) return VAMPTEST_ERROR_POINTER_INVALID;

  // By default, run everything.
  p_results->m_help = false;
  p_results->m_suite_name = NULL;
  p_results->m_suite_length = 0;
  p_results->m_test_name = NULL;

  for (int i = 1; i < argc; i++)
  {
    const char *arg = argv[i];

    if (strcmp(arg, "--help") == 0 || strcmp(arg, "-h") == 0)
    {
      p_results->m_help = true;
      return VAMPTEST_SUCCESS;
    }

    // Any other option belongs to the user (see vamptestUserEntryPoint).
    if (arg[0] == '-') continue;

    if (p_results->m_suite_name)
    {
      fprintf(
          stderr, 
          "Only one suite or test can be selected, unexpected '%s'. See --help.\n", arg
      );
      return VAMPTEST_ERROR_CLI_INVALID;
    }

    // Split "suite.test" at the dot. Without a dot, it's a whole suite.
    const char *dot = strchr(arg, '.');
    size_t suite_length = dot ? (size_t)(dot - arg) : strlen(arg);

    if (suite_length == 0 || (dot && dot[1] == '\0'))
    {
      fprintf(
          stderr,
          "Invalid name '%s', expected suite or suite.test. See --help.\n", arg
      );
      return VAMPTEST_ERROR_CLI_INVALID;
    }

    p_results->m_suite_name = arg;
    p_results->m_suite_length = suite_length;
    p_results->m_test_name = dot ? dot + 1 : NULL;
  }

  return VAMPTEST_SUCCESS;
}


void vamptestCliHelp(const char * const p_executable)
{
  const char *name = p_executable ? p_executable : "unittests";

  printf(
    "Usage: %s [options] [suite | suite.test]\n"
    "\n"
    "  %s             Run all the tests\n"
    "  %s math        Run all the tests of the suite 'math'\n"
    "  %s math.add    Run only the test 'add' of the suite 'math'\n"
    "\n"
    "Options:\n"
    "  -h, --help     Show this help\n",
    name, name, name, name
  );
}


bool vamptestCliMatches(
  const VamptestCliResults * const p_results,
  const VamptestNode * const p_node
)
{
  // Nothing selected, everything matches.
  if ( !p_results || !p_results->m_suite_name ) return true;

  // m_suite_name isn't terminated at the dot, so compare using its length.
  if (strlen(p_node->m_suite_name) != p_results->m_suite_length)
    return false;

  if (memcmp(p_node->m_suite_name, p_results->m_suite_name, p_results->m_suite_length) != 0)
    return false;

  return !p_results->m_test_name || strcmp(p_node->m_test_name, p_results->m_test_name) == 0;
}
