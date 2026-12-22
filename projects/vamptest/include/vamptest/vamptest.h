#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h> // IWYU pragma: keep (abort in VAMPTEST_TEST)

/**
 * @author Nikolaos Bampaliaris
 * @file vamptest.h
 * @brief Basic unit testing framework with automated registration.
 * 
 * This is a basic unit testing framework written in C11
 * which I wrote for testing my vampengine algorithms
 * and data structures.
 *
 */


#define VAMPTEST_UNUSED(x) ((void)(x))


#if defined(__GNUC__)
  #define VAMPTEST_FORMAT_GUARD(fmt_pos, args_pos)\
    __attribute__((format(printf, fmt_pos, args_pos)))
#else
  #define VAMPTEST_FORMAT_GUARD(fmt_pos, args_pos)
#endif


#define VAMPTEST_ERROR_NO_TESTS_MATCHED -4
#define VAMPTEST_ERROR_CLI_INVALID -3
#define VAMPTEST_ERROR_OUT_OF_MEMORY -2
#define VAMPTEST_ERROR_POINTER_INVALID -1
#define VAMPTEST_SUCCESS 0
#define VAMPTEST_TEST_FAILED 1
#define VAMPTEST_TEST_PASSED 2
#define VAMPTEST_TESTS_FAILED 3

typedef struct VamptestApp VamptestApp;
typedef struct VamptestNode VamptestNode;
typedef void (*VamptestFunc)(VamptestNode *vamp_private_test_node_);

typedef void (*VamptestUserBeforeAllTests)(void);
typedef void (*VamptestUserAfterAllTests)(void);
typedef void (*VamptestUserBefore)(const char *p_suite_name, const char *p_test_name);
typedef void (*VamptestUserAfter)(const char *p_suite_name, const char *p_test_name);


typedef struct VamptestUserOptions
{
  VamptestUserBeforeAllTests m_before_all;
  VamptestUserAfterAllTests m_after_all;
} VamptestUserOptions;

/**
 * @brief What the user selected through the command line.
 *
 * The names point inside argv, nothing here must be freed.
 */
typedef struct VamptestCliResults
{
  bool m_help;              // --help or -h was given.
  const char *m_suite_name; // NULL runs everything. Ends at m_suite_length, not at '\0'.
  size_t m_suite_length;
  const char *m_test_name;  // NULL runs the whole suite.
} VamptestCliResults;


/**
 * @brief Initializes the user options.
 *
 * The user should NOT call this, vamptest does it.
 *
 * @param[out] p_options The options object to initialize.
 */
void vamptestUserOptionsInit(VamptestUserOptions *p_options);

/**
 * @brief The user must define this function.
 *
 * It's called by the vamptest engine, passing the CLI arguments
 * to the user, and provides an options parameter that the user can write to.
 *
 * @param[in] argc The number of CLI params, including the executable name.
 * @param[in] argv The array with all the CLI param strings.
 * @param[out] p_options The options instance that you can write to.
 */
void vamptestUserEntryPoint(int argc, char **argv, VamptestUserOptions *p_options);



/**
 * @brief Creates the vamptest application.
 *
 * The user should NOT call this, vamptest does it.
 *
 * @param[in/out] p_app The app placeholder.
 * @returns A vamptest status code.
 */
int32_t vamptestAppCreate(VamptestApp **p_app);

/**
 * @brief Destroys the vamptest application.
 *
 * The user should NOT call this, vamptest does it.
 *
 * @param[in/out] p_app The app placeholder.
 * @returns A vamptest status code.
 */
int32_t vamptestAppDestroy(VamptestApp **p_app);

/**
 * @brief Registers a test to the application.
 *
 * The user should NOT call this, the VAMPTEST_TEST macro does.
 *
 * @param[in] p_app The app instance.
 * @param[in] p_suite_name The suite name.
 * @param[in] p_test_name The test name.
 * @param[in] p_func The test function that runs the test.
 * @param[in] p_before A function that runs before the test.
 * @param[in] p_after A function that runs after the test.
 * @returns A vamptest status code.
 */
int32_t vamptestAppRegisterTest(
  VamptestApp *p_app,
  const char *p_suite_name,
  const char *p_test_name,
  const VamptestFunc p_func,
  const VamptestUserBefore p_before,
  const VamptestUserAfter p_after
);

/**
 * @brief Parses the CLI options.
 *
 * The user should NOT call it, the vamptest does.
 *
 * @param[in] argc The arguments number (argv lenght).
 * @param[in] argv The argument string list.
 * @param[out] p_results The results objects to write.
 * @returns A vamptest status code.
 */
int32_t vamptestCliParse(int argc, char **argv, VamptestCliResults *p_results);

/**
 * @brief Prints a help message for the CLI.
 *
 * The user should NOT call it, the vamptest does.
 *
 * @param[in] p_executable The executable name.
 */
void vamptestCliHelp(const char *p_executable);

/**
 * @brief Runs the vamptest application.
 *
 * The user should NOT call it, the vamptest does.
 *
 * @param[in] p_app The application instance.
 * @param[in] p_cli The CLI results.
 * @returns A vamptest status code.
 */
int32_t vamptestAppRun(VamptestApp *p_app, const VamptestCliResults *p_cli);


/**
 * @brief Asserts a test.
 *
 * The user should NOT call it, the appropriate macro does.
 *
 * @param[in] p_node The test node instance.
 * @param[in] p_status The status code to set (vamptest status).
 * @param[in] p_file The file where the macro was placed.
 * @param[in] line The line where the macro was placed.
 * @param[in] p_cond The condition used in the macro as a string.
 * @param[in] p_format The printf like format string.
 * @param[in] ... va_args.
 */
void vamptestAssertNode(
  VamptestNode * const p_node,
  const char p_status,
  const char * const p_file,
  const int line,
  const char * const p_cond,
  const char * const p_format,
  ...
) VAMPTEST_FORMAT_GUARD(6, 7);


/**
 * @brief Whether an assertion in the test has failed so far.
 *
 * The user should NOT call it, VAMPTEST_HELPER_CALL does.
 *
 * @param[in] p_node The test node instance.
 *
 * @returns true if the test has failed, or if p_node is NULL.
 */
bool vamptestNodeFailed(const VamptestNode * const p_node);


/**
 * @brief The application entry point.
 *
 * The user must #define VAMPTEST_ENTRY at exactly ONE source file
 * before including this header, in order to define the entry point.
 */
extern VamptestApp *vamp_global_app_instance_;
#ifdef VAMPTEST_ENTRY
  VamptestApp *vamp_global_app_instance_ = NULL;

  int main(int argc, char **argv)
  {
    // Parse the command line.
    VamptestCliResults cli;
    int32_t status = vamptestCliParse(argc, argv, &cli);

    if (status != VAMPTEST_SUCCESS || cli.m_help)
    {
      if (cli.m_help) vamptestCliHelp(argv[0]);
      if (vamp_global_app_instance_) vamptestAppDestroy(&vamp_global_app_instance_);
      return status;
    }

    // Create and initialize user options.
    VamptestUserOptions user_options;
    vamptestUserOptionsInit(&user_options);

    // Run user entry point.
    vamptestUserEntryPoint(argc, argv, &user_options);

    // Run the application.
    if (user_options.m_before_all) user_options.m_before_all();
    status = vamptestAppRun(vamp_global_app_instance_, &cli);
    if (user_options.m_after_all) user_options.m_after_all();

    // Delete the application.
    int32_t del_status = VAMPTEST_SUCCESS ;
    if (vamp_global_app_instance_)
      del_status = vamptestAppDestroy(&vamp_global_app_instance_);

    return del_status < 0 ? del_status : status;
  }
#endif



#if defined(_MSC_VER)
  #pragma section(".CRT$XCU", read)
  #define VAMP_ON_START(func)\
    static void func(void);\
    __declspec(allocate(".CRT$XCU")) void (*func##_ptr)(void) = func;\
    __pragma(comment(linker, "/include:" #func "_ptr"))\
    static void func(void)

#elif defined(__GNUC__)
  #define VAMP_ON_START(func)\
    __attribute__((constructor)) static void func(void)

#else
  #error Compiler is not supported.

#endif

/**
 * @brief Declares and registers a test.
 *
 * Use this to write your own tests.
 *
 * @param[in] suite_name The suite name the test belongs to.
 * @param[in] test_name The test name.
 * @param[in] before A function that runs before of this test.
 * @param[in] after A function that runs after this test.
 */
#define VAMPTEST_TEST(suite_name, test_name, before, after)\
  char vamptest_unique_##suite_name##_##test_name = 0;\
  static void suite_name##_##test_name(VamptestNode *vamp_private_test_node_);\
  VAMP_ON_START(suite_name##_##test_name##_start)\
  {\
    if (!vamp_global_app_instance_)\
      vamptestAppCreate(&vamp_global_app_instance_);\
    if (vamptestAppRegisterTest(\
          vamp_global_app_instance_, #suite_name, #test_name,\
          suite_name##_##test_name, before, after) != VAMPTEST_SUCCESS)\
      abort();\
  }\
  static void suite_name##_##test_name(VamptestNode *vamp_private_test_node_)


/**
 * @brief Assertion macro to use in your tests bodies.
 *
 * @param[in] cond The condition. If false, the assertion fails.
 * @param[in] ... printf like format "%" plus arguments.
 */
#define VAMPTEST_ASSERT(cond, ...)\
  do\
  {\
    if ( cond ){}\
    else\
    {\
      vamptestAssertNode(\
        vamp_private_test_node_,\
        VAMPTEST_TEST_FAILED,\
        __FILE__,\
        __LINE__,\
        #cond,\
        " " __VA_ARGS__\
      );\
      return;\
    }\
  } while (0)



/**
 * @brief Defines a helper function that can use VAMPTEST_ASSERT.
 *
 * The helper is static void: it is private to its .c file, so other test
 * files can use the same name, and it returns results only through its
 * parameters. Write the helper's own parameters after its name. The macro
 * adds the hidden test node parameter that VAMPTEST_ASSERT needs:
 *
 *   VAMPTEST_HELPER_FUNC(checkSum, int p_a, int p_b, int p_sum)
 *   {
 *     VAMPTEST_ASSERT(p_a + p_b == p_sum);
 *   }
 *
 * Call it only with VAMPTEST_HELPER_CALL. A helper that is never called
 * gives an unused-function warning.
 *
 * @param[in] func_name The helper's name.
 * @param[in] ... The helper's parameters. At least one is required (C11).
 */
#define VAMPTEST_HELPER_FUNC(func_name, ...)\
  static void func_name(VamptestNode *vamp_private_test_node_, __VA_ARGS__)

/**
 * @brief Calls a helper defined with VAMPTEST_HELPER_FUNC.
 *
 * Use it in a test body or in another helper. If an assertion inside the
 * helper fails, the caller returns too, so the test stops exactly as if
 * the assertion had been written in the test itself:
 *
 *   VAMPTEST_HELPER_CALL(checkSum, 2, 3, 5);
 *
 * A failure is reported at the line of the assertion inside the helper,
 * not at the line of this call.
 *
 * @param[in] func_name The helper's name.
 * @param[in] ... The arguments for the helper's parameters.
 */
#define VAMPTEST_HELPER_CALL(func_name, ...)\
  do\
  {\
    func_name(vamp_private_test_node_, __VA_ARGS__);\
    if ( vamptestNodeFailed(vamp_private_test_node_) ) return;\
  } while (0)

