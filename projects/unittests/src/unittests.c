#define VAMPTEST_ENTRY
#include <vamptest/vamptest.h>
#include <stdio.h>

VAMPTEST_TEST(math, add, NULL, NULL)
{
  VAMPTEST_ASSERT(1 == 2, "this is a failure");
}

VAMPTEST_TEST(math, mult, NULL, NULL)
{
  VAMPTEST_ASSERT(1*2 == 2);
}

void vamptestUserEntryPoint(int argc, char **argv, VamptestUserOptions *p_options)
{
  printf("UserEntryPoint Works!\n");
}

