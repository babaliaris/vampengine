#define VAMPTEST_ENTRY
#include <vamptest/vamptest.h>
#include <stdio.h>

VAMPTEST_TEST(cpu, instructions, NULL, NULL)
{
  VAMPTEST_ASSERT(1+1 == 2);
  VAMPTEST_ASSERT(1*2 == 2);
  VAMPTEST_ASSERT(10.0f / 2.0f == 5.0f);
}


void vamptestUserEntryPoint(int argc, char **argv, VamptestUserOptions *p_options)
{
  VAMPTEST_UNUSED(argc); VAMPTEST_UNUSED(argv); VAMPTEST_UNUSED(p_options);
  printf("UserEntryPoint Works!\n");
}

