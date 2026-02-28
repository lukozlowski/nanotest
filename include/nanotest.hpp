/*******************************************************************************
   Copyright 2024-2025 Łukasz Kozłowski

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

#ifndef __cplusplus
#error This version of NanoTest should be used to test C++ code. For C version include "nanotest.h".
#endif // __cplusplus

#ifndef NANOTEST_HPP_INCLUDED
#define NANOTEST_HPP_INCLUDED

#ifdef NANOTEST_NO_STD_LIB
#error Not implemented.
#else // NANOTEST_NO_STD_LIB
#include <cstdio>
#endif // NANOTEST_NO_STD_LIB

namespace nanotest {

#if defined(__cpp_exceptions) && __cpp_exceptions >= 199711L
constexpr bool EXCEPTIONS_ENABLED = true;
#else
constexpr bool EXCEPTIONS_ENABLED = false;
#endif

namespace utils {

[[noreturn]] inline void abort() noexcept {
  // TODO: check compiler
  __builtin_trap();
}

constexpr inline void assertion(const bool expression) noexcept {
  if (!expression) {
    abort();
  }
}

/// @brief Copy at most maxLength chars from source to destination (including
/// NULL terminator).
///         PRECONDITION: length of destination buffer > 0.
/// @param source - pointer to source char array.
/// @param destination - pointer to destination buffer.
/// @param destinationSize - size of destination buffer.
/// @return True if source CString was copied to destination buffer, false if
/// destination buffer is too small.
constexpr inline bool copyCString(const char *source, char *destination,
                                  size_t destinationSize) noexcept {
  utils::assertion(destinationSize > 0);
  while (destinationSize-- > 0) {
    *destination = *source;
    if (*source == '\0') {
      return true;
    }
    ++source;
    ++destination;
  }
  *destination = '\0';
  return false;
}

/// @brief Check if two NULL terminated strings contains the same characters.
/// @param string1 - pointer to first string.
/// @param string2 - pointer to second string
/// @return True if string1 and string2 are equal, otherwise false.
constexpr inline bool areCStringsEqual(const char *string1,
                                       const char *string2) noexcept {
  while (*string1 == *string2) {
    if (*string1 == '\0') {
      return true;
    }
    ++string1;
    ++string2;
  }
  return false;
}

constexpr inline bool doCStringStartsWith(const char *string,
                                          const char *prefix) noexcept {
  while (*prefix != '\0') {
    if (*string != *prefix) {
      return false;
    }
    ++string;
    ++prefix;
  }
  return true;
}

constexpr inline size_t getCStringLength(const char *string) noexcept {
  size_t result = 0;
  while (*string != '\0') {
    ++result;
    ++string;
  }
  return result;
}

} // namespace utils

class Test;

class TestRunner {
public:
  static TestRunner &get() noexcept;

  void registerTest(Test *test) noexcept;
  void runAllTests() noexcept;
  void runSingleTest(const char *qualifiedTestName) noexcept;
  void printSummary() const noexcept;
  void printRegisteredTests() const noexcept;
  unsigned int getFailedTestsCount() const noexcept;

private:
  static inline constexpr unsigned int MAX_TESTS_COUNT = 100;

  unsigned int registeredTestsCount_ = 0;
  Test *registeredTests_[MAX_TESTS_COUNT];
  unsigned int passedTestsCount_ = 0;
  unsigned int failedTestsCount_ = 0;

  TestRunner() noexcept = default;

  void run(Test &test) noexcept;
};

struct TestFailureMessage {
  static inline constexpr unsigned int MAX_FAILURE_MESSAGE_LENGTH = 256;

  char message[MAX_FAILURE_MESSAGE_LENGTH] = "";
};

class TestRunResult {
public:
  constexpr TestRunResult() noexcept = default;

  constexpr TestFailureMessage &testFailed(const char *fileName,
                                           unsigned int lineNumber) noexcept;
  constexpr bool isFailed() const noexcept;

private:
  TestFailureMessage failureMessage_;
  const char *fileName_ = nullptr;
  unsigned int lineNumber_ = 0;

  friend class Test;
};

class Test {
public:
  Test(const char *testSuiteName, const char *testName) noexcept;

  const char *testSuiteName() const noexcept;
  const char *testName() const noexcept;
  bool run() noexcept;
  virtual void testBody() noexcept(EXCEPTIONS_ENABLED) = 0;

protected:
  TestRunResult runResult_;

private:
  static inline constexpr size_t MAX_TESTSUITE_NAME_LENGTH = 64;
  static inline constexpr size_t MAX_TEST_NAME_LENGTH = 128;

  char testSuiteName_[MAX_TESTSUITE_NAME_LENGTH];
  char testName_[MAX_TEST_NAME_LENGTH];
};

constexpr inline TestFailureMessage &
TestRunResult::testFailed(const char *fileName,
                          unsigned int lineNumber) noexcept {
  fileName_ = fileName;
  lineNumber_ = lineNumber;
  return failureMessage_;
}

constexpr inline bool TestRunResult::isFailed() const noexcept {
  return fileName_ != nullptr && lineNumber_ != 0 &&
         failureMessage_.message[0] != '\0';
}

inline TestRunner &TestRunner::get() noexcept {
  static TestRunner instance;
  return instance;
}

inline void TestRunner::registerTest(Test *test) noexcept {
  utils::assertion(registeredTestsCount_ < MAX_TESTS_COUNT);
  registeredTests_[registeredTestsCount_] = test;
  ++registeredTestsCount_;
}

inline void TestRunner::runAllTests() noexcept {
  for (unsigned int i = 0; i < registeredTestsCount_; ++i) {
    run(*registeredTests_[i]);
  }
}

inline void TestRunner::runSingleTest(const char *qualifiedTestName) noexcept {
  for (unsigned int i = 0; i < registeredTestsCount_; ++i) {
    Test &test = *registeredTests_[i];
    if (utils::doCStringStartsWith(qualifiedTestName, test.testSuiteName())) {
      size_t testSuiteNameLength =
          utils::getCStringLength(test.testSuiteName());
      if (qualifiedTestName[testSuiteNameLength] == '.') {
        const char *testName = qualifiedTestName + testSuiteNameLength + 1;
        if (utils::areCStringsEqual(testName, test.testName())) {
          run(test);
        }
      }
    }
  }
}

inline void TestRunner::printSummary() const noexcept {
  std::printf("\nSummary:\n");
  std::printf("%d tests ran.\n", passedTestsCount_ + failedTestsCount_);
  std::printf("Passed: %d\n", passedTestsCount_);
  if (failedTestsCount_ > 0) {
    std::printf("FAILED: %d\n", failedTestsCount_);
  }
}

inline void TestRunner::printRegisteredTests() const noexcept {
  for (unsigned int i = 0; i < registeredTestsCount_; ++i) {
    std::printf("%s.%s\n", registeredTests_[i]->testSuiteName(),
                registeredTests_[i]->testName());
  }
}

inline unsigned int TestRunner::getFailedTestsCount() const noexcept {
  return failedTestsCount_;
}

inline void TestRunner::run(Test &test) noexcept {
  bool testPassed = test.run();
  if (testPassed) {
    ++passedTestsCount_;
  } else {
    ++failedTestsCount_;
  }
}

inline Test::Test(const char *testSuiteName, const char *testName) noexcept {
  utils::copyCString(testSuiteName, testSuiteName_, MAX_TESTSUITE_NAME_LENGTH);
  utils::copyCString(testName, testName_, MAX_TEST_NAME_LENGTH);
  TestRunner::get().registerTest(this);
}

inline const char *Test::testSuiteName() const noexcept {
  return testSuiteName_;
}

inline const char *Test::testName() const noexcept { return testName_; }

inline bool Test::run() noexcept {
  std::printf("Running test %s.%s...\n", testSuiteName_, testName_);
  if constexpr (EXCEPTIONS_ENABLED) {
    try {
      this->testBody();
    } catch (...) {
      std::printf("Test %s.%s           FAILED!\n", testSuiteName_, testName_);
      std::printf("  Error: unhandled exception.\n");
      return false;
    }
  } else {
    this->testBody();
  }
  if (runResult_.isFailed()) {
    std::printf("Test %s.%s           FAILED!\n", testSuiteName_, testName_);
    std::printf("  Error: %s at %s:%d.\n", runResult_.failureMessage_.message,
                runResult_.fileName_, runResult_.lineNumber_);
    return false;
  } else {
    std::printf("Test %s.%s           passed.\n", testSuiteName_, testName_);
    return true;
  }
}

inline int main(int argc, char **argv) {
  if (argc == 1) {
    nanotest::TestRunner &testRunner = nanotest::TestRunner::get();
    testRunner.runAllTests();
    testRunner.printSummary();
    return testRunner.getFailedTestsCount();
  } else if ((argc == 2) &&
             (utils::areCStringsEqual("--list-tests", argv[1]))) {
    nanotest::TestRunner::get().printRegisteredTests();
    return 0;
  } else if ((argc == 3) && (utils::areCStringsEqual("--run-test", argv[1]))) {
    nanotest::TestRunner &testRunner = nanotest::TestRunner::get();
    testRunner.runSingleTest(argv[2]);
    testRunner.printSummary();
    return testRunner.getFailedTestsCount();
  }
  std::printf("Usage: %s [OPTION]\n", argv[0]);
  std::printf("Run all registered tests.\n\n");
  std::printf("Options:\n");
  std::printf("  --list-tests      print names of all registered tests\n");
  std::printf("                    (in format TestSuiteName.TestName)\n");
  std::printf("  --run-test NAME   run single test \n");
  std::printf("                    (NAME in format TestSuiteName.TestName)\n");
  std::printf("Exit status:\n");
  std::printf("  0 if OK (all tests passed),\n");
  std::printf(
      "  > 0 if some tests failed (exit status = number of failed tests).\n");
  return 0;
}

} // namespace nanotest

#define TEST(test_suite_name, test_case_name)                                  \
  namespace nanotest {                                                         \
  namespace tests {                                                            \
  class Test_##test_suite_name##_##test_case_name : public ::nanotest::Test {  \
  public:                                                                      \
    Test_##test_suite_name##_##test_case_name() noexcept                       \
        : Test(#test_suite_name, #test_case_name) {}                           \
    void testBody() noexcept(::nanotest::EXCEPTIONS_ENABLED) override;         \
  } Test_##test_suite_name##_##test_case_name##_instance;                      \
  }                                                                            \
  }                                                                            \
  void nanotest::tests::Test_##test_suite_name##_##test_case_name::            \
      testBody() noexcept(nanotest::EXCEPTIONS_ENABLED)

#define RUN_ALL_TESTS                                                          \
  nanotest::TestRunner::get().runAllTests();                                   \
  nanotest::TestRunner::get().printSummary();

#define NANOTEST_MAIN                                                          \
  int main(int argc, char **argv) { return nanotest::main(argc, argv); }

#define ASSERT_TRUE(expression)                                                \
  if ((expression) != true) {                                                  \
    auto &failureMessage = runResult_.testFailed(__FILE__, __LINE__);          \
    std::snprintf(failureMessage.message,                                      \
                  nanotest::TestFailureMessage::MAX_FAILURE_MESSAGE_LENGTH,    \
                  "%s != true, where\n    %s = %d\n", #expression,             \
                  #expression, expression);                                    \
    return;                                                                    \
  }

#define ASSERT_FALSE(expression)                                               \
  if ((expression) != false) {                                                 \
    auto &failureMessage = runResult_.testFailed(__FILE__, __LINE__);          \
    std::snprintf(failureMessage.message,                                      \
                  nanotest::TestFailureMessage::MAX_FAILURE_MESSAGE_LENGTH,    \
                  "%s != false, where\n    %s = %d\n", #expression,            \
                  #expression, expression);                                    \
    return;                                                                    \
  }

#define ASSERT_EQ(lhs, rhs)                                                    \
  if (lhs != rhs) {                                                            \
    auto &failureMessage = runResult_.testFailed(__FILE__, __LINE__);          \
    std::snprintf(failureMessage.message,                                      \
                  nanotest::TestFailureMessage::MAX_FAILURE_MESSAGE_LENGTH,    \
                  "%s != %s, where\n    %s = %lld\n    %s = %lld\n", #lhs,     \
                  #rhs, #lhs, static_cast<long long int>(lhs), #rhs,           \
                  static_cast<long long int>(rhs));                            \
    return;                                                                    \
  }

#define ASSERT_NE(lhs, rhs)                                                    \
  if (lhs == rhs) {                                                            \
    auto &failureMessage = runResult_.testFailed(__FILE__, __LINE__);          \
    std::snprintf(failureMessage.message,                                      \
                  nanotest::TestFailureMessage::MAX_FAILURE_MESSAGE_LENGTH,    \
                  "%s == %s, where\n    %s = %lld\n    %s = %lld\n", #lhs,     \
                  #rhs, #lhs, static_cast<long long int>(lhs), #rhs,           \
                  static_cast<long long int>(rhs));                            \
    return;                                                                    \
  }

#define ASSERT_LT(lhs, rhs)                                                    \
  if (lhs >= rhs) {                                                            \
    auto &failureMessage = runResult_.testFailed(__FILE__, __LINE__);          \
    std::snprintf(failureMessage.message,                                      \
                  nanotest::TestFailureMessage::MAX_FAILURE_MESSAGE_LENGTH,    \
                  "%s >= %s, where\n    %s = %lld\n    %s = %lld\n", #lhs,     \
                  #rhs, #lhs, static_cast<long long int>(lhs), #rhs,           \
                  static_cast<long long int>(rhs));                            \
    return;                                                                    \
  }

#define ASSERT_LE(lhs, rhs)                                                    \
  if (lhs > rhs) {                                                             \
    auto &failureMessage = runResult_.testFailed(__FILE__, __LINE__);          \
    std::snprintf(failureMessage.message,                                      \
                  nanotest::TestFailureMessage::MAX_FAILURE_MESSAGE_LENGTH,    \
                  "%s > %s, where\n    %s = %lld\n    %s = %lld\n", #lhs,      \
                  #rhs, #lhs, static_cast<long long int>(lhs), #rhs,           \
                  static_cast<long long int>(rhs));                            \
    return;                                                                    \
  }

#define ASSERT_GT(lhs, rhs)                                                    \
  if (lhs <= rhs) {                                                            \
    auto &failureMessage = runResult_.testFailed(__FILE__, __LINE__);          \
    std::snprintf(failureMessage.message,                                      \
                  nanotest::TestFailureMessage::MAX_FAILURE_MESSAGE_LENGTH,    \
                  "%s <= %s, where\n    %s = %lld\n    %s = %lld\n", #lhs,     \
                  #rhs, #lhs, static_cast<long long int>(lhs), #rhs,           \
                  static_cast<long long int>(rhs));                            \
    return;                                                                    \
  }

#define ASSERT_GE(lhs, rhs)                                                    \
  if (lhs < rhs) {                                                             \
    auto &failureMessage = runResult_.testFailed(__FILE__, __LINE__);          \
    std::snprintf(failureMessage.message,                                      \
                  nanotest::TestFailureMessage::MAX_FAILURE_MESSAGE_LENGTH,    \
                  "%s < %s, where\n    %s = %lld\n    %s = %lld\n", #lhs,      \
                  #rhs, #lhs, static_cast<long long int>(lhs), #rhs,           \
                  static_cast<long long int>(rhs));                            \
    return;                                                                    \
  }

#define ASSERT_NO_THROW(statement)                                             \
  {                                                                            \
    bool exceptionThrown = false;                                              \
    try {                                                                      \
      statement;                                                               \
    } catch (...) {                                                            \
      exceptionThrown = true;                                                  \
    }                                                                          \
    if (exceptionThrown) {                                                     \
      auto &failureMessage = runResult_.testFailed(__FILE__, __LINE__);        \
      std::snprintf(failureMessage.message,                                    \
                    nanotest::TestFailureMessage::MAX_FAILURE_MESSAGE_LENGTH,  \
                    "Statement: " #statement " thrown an exception");          \
    }                                                                          \
  }

#endif // NANOTEST_HPP_INCLUDED
