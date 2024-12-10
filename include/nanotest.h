/*******************************************************************************
   Copyright 2024 Łukasz Kozłowski

   Licensed under the Apache License, Version 2.0 (the "License");
   you may not use this file except in compliance with the License.
   You may obtain a copy of the License at

       http://www.apache.org/licenses/LICENSE-2.0

   Unless required by applicable law or agreed to in writing, software
   distributed under the License is distributed on an "AS IS" BASIS,
   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
   See the License for the specific language governing permissions and
   limitations under the License.
*******************************************************************************/

#ifdef __cplusplus
#error This version of NanoTest should be used to test C code. For C++ version include "nanotest.hpp".
#endif  // __cplusplus

#ifndef NANOTEST_H_INCLUDED
#define NANOTEST_H_INCLUDED

#include <stdio.h>


#define NANOTEST_MAX_ERROR_MESSAGE_LENGTH 256

typedef struct NanoTest_TestRunResult {
    char errorMessage[NANOTEST_MAX_ERROR_MESSAGE_LENGTH];
    const char* fileName;
    int lineNumber;
} NanoTest_TestRunResult;

#ifdef NANOTEST_GENERATE_TEST_RUN_SUMMARY

typedef struct NanoTest_TestsRunSummary {
    unsigned int passedCount;
    unsigned int failedCount;
} NanoTest_TestsRunSummary;

#define NANOTEST_INITIALIZE_TESTS_RUN_SUMMARY \
    NanoTest_TestsRunSummary testsRunSummary = {.passedCount = 0, .failedCount = 0};

#define NANOTEST_COUNT_TEST_RUN_AS_PASSED testsRunSummary.passedCount++;
#define NANOTEST_COUNT_TEST_RUN_AS_FAILED testsRunSummary.failedCount++;

#define NANOTEST_PRINT_TESTS_RUN_SUMMARY                                                               \
    {                                                                                         \
        printf("\nSummary:\n");                                                               \
        printf("%d tests ran.\n", testsRunSummary.passedCount + testsRunSummary.failedCount); \
        printf("Passed: %d\n", testsRunSummary.passedCount);                                  \
        if (testsRunSummary.failedCount > 0) {                                                \
            printf("FAILED: %d\n", testsRunSummary.failedCount);                              \
        }                                                                                     \
    }

#define NANOTEST_FAILED_TESTS_COUNT testsRunSummary.failedCount

#else

#define NANOTEST_INITIALIZE_TESTS_RUN_SUMMARY (void)0;
#define NANOTEST_COUNT_TEST_RUN_AS_PASSED (void)0;
#define NANOTEST_COUNT_TEST_RUN_AS_FAILED (void)0;
#define NANOTEST_PRINT_TEST_RUNS_SUMMARY (void)0;
#define NANOTEST_FAILED_TESTS_COUNT 0

#endif  // NANOTEST_GENERATE_TEST_RUN_SUMMARY

#define RUN_BEFORE_TESTS() void NanoTest_globalSetUp()

#define RUN_AFTER_TESTS() void NanoTest_globalTearDown()

#define TEST(test_suite_name, test_case_name) \
    void NanoTest_TestBody_##test_suite_name##_##test_case_name(TestRunResult* testRunResult)

#define RUN_TEST(test_suite_name, test_case_name)                                                           \
    {                                                                                                       \
        printf("Running test %s.%s... ", #test_suite_name, #test_case_name);                                \
        fflush(stdout);                                                                                     \
        NanoTest_TestRunResult result = {.lineNumber = 0};                                                  \
        void NanoTest_TestBody_##test_suite_name##_##test_case_name(NanoTest_TestRunResult* testRunResult); \
        NanoTest_TestBody_##test_suite_name##_##test_case_name(&result);                                    \
        if (0 == result.lineNumber) {                                                                       \
            printf("passed.\n");                                                                            \
            COUNT_TEST_RUN_AS_PASSED                                                                        \
        } else {                                                                                            \
            printf("FAILED!\n");                                                                            \
            printf("  Error: %s at %s:%d\n", result.errorMessage, result.fileName,                          \
                   result.lineNumber);                                                                      \
            COUNT_TEST_RUN_AS_FAILED                                                                        \
        }                                                                                                   \
    }

#define ASSERT_EQ(lhs, rhs)                                                                         \
    if (lhs != rhs) {                                                                               \
        snprintf(testRunResult->errorMessage, NANOTEST_MAX_ERROR_MESSAGE_LENGTH,                    \
                 "%s != %s, where\n    %s = %d\n    %s = %d\n", #lhs, #rhs, #lhs, lhs, #rhs, rhs);  \
        testRunResult->fileName = __FILE__;                                                         \
        testRunResult->lineNumber = __LINE__;                                                       \
        return;                                                                                     \
    }

#define ASSERT_NE(lhs, rhs)                                                                         \
    if (lhs == rhs) {                                                                               \
        snprintf(testRunResult->errorMessage, NANOTEST_MAX_ERROR_MESSAGE_LENGTH,                    \
                 "%s == %s, where\n    %s = %d\n    %s = %d\n", #lhs, #rhs, #lhs, lhs, #rhs, rhs);  \
        testRunResult->fileName = __FILE__;                                                         \
        testRunResult->lineNumber = __LINE__;                                                       \
        return;                                                                                     \
    }

#endif  // NANOTEST_H_INCLUDED
