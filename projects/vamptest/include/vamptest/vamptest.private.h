#pragma once
#include "vamptest.h"

// Includes '\0' (null termination character).
#define VAMPTEST_STR_MAX_LENGTH 1024

typedef struct VamptestNode
{
  char m_suite_name[VAMPTEST_STR_MAX_LENGTH];
  char m_test_name[VAMPTEST_STR_MAX_LENGTH];
  char m_status;

  struct VamptestNode *m_next;

  VamptestFunc m_func;
  VamptestUserBefore m_before;
  VamptestUserAfter m_after;

} VamptestNode;


typedef struct VamptestApp
{
  uint32_t m_total_tests;
  uint32_t m_total_run;
  uint32_t m_total_failed;
  uint32_t m_total_passed;

  VamptestNode *m_head;
  VamptestNode *m_tail;
} VamptestApp;

bool vamptestCliMatches(const VamptestCliResults *p_results, const VamptestNode *p_node);

