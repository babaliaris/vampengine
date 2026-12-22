#include <vamptest/vamptest.h>
#include <vamptest/vamptest.private.h>
#include <vamptest/vamptest.print.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>


void vamptestUserOptionsInit(VamptestUserOptions *p_options)
{
  if ( !p_options ) return;

  p_options->m_before_all = NULL;
  p_options->m_after_all = NULL;
}

int32_t vamptestAppCreate(VamptestApp ** const p_app)
{
  if ( !p_app ) return VAMPTEST_ERROR_POINTER_INVALID;

  // Create the new app instance.
  *p_app = (VamptestApp *)malloc( sizeof(VamptestApp) );

  if ( !(*p_app) ) return VAMPTEST_ERROR_OUT_OF_MEMORY;

  // Initialize.
  (*p_app)->m_total_tests = 0;
  (*p_app)->m_total_run = 0;
  (*p_app)->m_total_failed = 0;
  (*p_app)->m_total_passed = 0;
  (*p_app)->m_head = NULL;
  (*p_app)->m_tail = NULL;

  return VAMPTEST_SUCCESS;
}


int32_t vamptestAppDestroy(VamptestApp ** const p_app)
{
  if ( !p_app || !(*p_app) ) return VAMPTEST_ERROR_POINTER_INVALID;

  // Destroy all the tests.
  VamptestNode *current = (*p_app)->m_head;
  VamptestNode *temp    = current;
  while (current)
  {
    current = current->m_next;
    free(temp);
    temp = current;
  }

  free( *p_app );

  *p_app = NULL;

  return VAMPTEST_SUCCESS;
}


int32_t vamptestAppRegisterTest(
  VamptestApp * const p_app,
  const char * const p_suite_name,
  const char * const p_test_name,
  const VamptestFunc p_func,
  const VamptestUserBefore p_before,
  const VamptestUserAfter p_after
)
{
  if ( !p_app || !p_suite_name || !p_test_name || !p_func) return VAMPTEST_ERROR_POINTER_INVALID;

  // Create the new test node.
  VamptestNode *new_node = (VamptestNode *)malloc( sizeof(VamptestNode) );

  if (!new_node) return VAMPTEST_ERROR_OUT_OF_MEMORY;

  // Initialize it.
  snprintf(new_node->m_suite_name, VAMPTEST_STR_MAX_LENGTH, "%s", p_suite_name);
  snprintf(new_node->m_test_name, VAMPTEST_STR_MAX_LENGTH, "%s", p_test_name);
  new_node->m_status = VAMPTEST_TEST_PASSED;
  new_node->m_next = NULL;
  new_node->m_func = p_func;
  new_node->m_before = p_before;
  new_node->m_after = p_after;

  p_app->m_total_tests++; // Increase the total tests registered.

  // This is the first test node entering the list.
  if (p_app->m_head == NULL)
  {
    assert(p_app->m_tail == NULL && "When the list is empty, tail must be NULL too!");
    p_app->m_head = new_node;
    p_app->m_tail = new_node;
  }

  // Append the list with a new test node.
  else
  {
    assert(p_app->m_tail != NULL && "At this point, the tail must have a value!");
    assert(p_app->m_tail->m_next == NULL && "At this point, the tail must be the tail :P");

    // Make the connection.
    p_app->m_tail->m_next = new_node;
    p_app->m_tail = new_node;
  }

  return VAMPTEST_SUCCESS;
}


int32_t vamptestAppRun(VamptestApp * const p_app, const VamptestCliResults *p_cli)
{
  if (!p_app) return VAMPTEST_ERROR_POINTER_INVALID;

  vamptestPrintInit();

  for (VamptestNode *current = p_app->m_head; current; current = current->m_next)
  {
    if ( !vamptestCliMatches(p_cli, current) ) continue;

    assert(current->m_func != NULL && "The test function must exist at this point.");

    vamptestPrintRun(current);

    if (current->m_before)
      current->m_before(current->m_suite_name, current->m_test_name);

    current->m_func(current);
    p_app->m_total_run++;

    if (current->m_after)
      current->m_after(current->m_suite_name, current->m_test_name);

    if (current->m_status == VAMPTEST_TEST_FAILED)
    {
      p_app->m_total_failed++;
      vamptestPrintFail(current);
    }

    else
    {
      p_app->m_total_passed++;
      vamptestPrintPass(current);
    }
  }

  if (p_app->m_total_run == 0)
  {
    fprintf(stderr, "No tests matched. See --help.\n");
    return VAMPTEST_ERROR_NO_TESTS_MATCHED;
  }

  vamptestPrintSummary(p_app);

  return p_app->m_total_failed > 0 ? VAMPTEST_TESTS_FAILED : VAMPTEST_SUCCESS;
}


void vamptestAssertNode(
  VamptestNode * const p_node,
  const char p_status,
  const char * const p_file,
  const int line,
  const char * const p_cond,
  const char * const p_format,
  ...
)
{
  if ( !p_node ) return;

  p_node->m_status = p_status;

  if (p_status == VAMPTEST_TEST_FAILED)
  {
    va_list args;
    va_start(args, p_format);
    vamptestPrintAssert(p_file, line, p_cond, p_format, args);
    va_end(args);
  }
}


bool vamptestNodeFailed(const VamptestNode * const p_node)
{
  // Without a node, stop the caller rather than let it go on.
  if ( !p_node ) return true;

  return p_node->m_status == VAMPTEST_TEST_FAILED;
}
