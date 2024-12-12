#!/bin/sh

rm -f ./main.c # Remove previous version of main.c file.
touch ./main.c # Create a new one.
# Generate first block - includes.
cat > ./main.c << EOF
#define NANOTEST_GENERATE_TEST_RUN_SUMMARY 1
#include "nanotest.h"

int main(int, char**) {
    NANOTEST_INITIALIZE_TESTS_RUN_SUMMARY
EOF
# Generate second block - if global setup function is defined run it before tests.
if grep -q 'RUN_BEFORE_TESTS()' ./tests.c; then
cat >> main.c << EOF
    void NanoTest_globalSetUp();
    NanoTest_globalSetUp();
EOF
fi
# Generate third block - run all tests defined in tests.c.
grep -e'^TEST' ./tests.c | sed 's/) {/)/' | sed 's/^TEST(/    RUN_TEST(/' >> ./main.c
# Generate fourth block - print test run summary.
cat >> ./main.c << EOF
    NANOTEST_PRINT_TESTS_RUN_SUMMARY
EOF
# Generate fifth block - if global teardown function is defined run it after tests.
if grep -q 'RUN_AFTER_TESTS()' ./tests.c; then
cat >> main.c << EOF
    void NanoTest_globalTearDown();
    NanoTest_globalTearDown();
EOF
# Generate last block - return number of failed tests as main result code.
cat >> main.c << EOF
    return NANOTEST_FAILED_TESTS_COUNT;
}

EOF
