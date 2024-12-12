#include "nanotest.hpp"

TEST(ExampleTests, PassedTest) {
    const int seven = 7;
    ASSERT_EQ(seven, 7);
    ASSERT_NE(0, 42);
    ASSERT_TRUE(42 > 2);
    const bool notTrue = false;
    ASSERT_FALSE(notTrue);
}

TEST(ExampleTests, FailedTest) {
    const int ten = 10;
    const int definitelyNotTen = 42;
    ASSERT_EQ(ten, definitelyNotTen);
}

NANOTEST_MAIN
