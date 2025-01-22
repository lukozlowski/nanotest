#include "nanotest.hpp"

TEST(ExampleTests, PassedTest) {
    const int seven = 7;
    ASSERT_EQ(seven, 7);
    ASSERT_NE(0, 42);
    ASSERT_LT(0, 42);
    ASSERT_LE(0, 42);
    ASSERT_TRUE(42 > 2);
    ASSERT_GT(42, 2);
    ASSERT_GE(42, 2);
    const bool notTrue = false;
    ASSERT_FALSE(notTrue);
}

TEST(ExampleTests, FailedTest) {
    const int ten = 10;
    const int definitelyNotTen = 42;
    ASSERT_EQ(ten, definitelyNotTen);
}

struct SomeException {};

void maybeThrowAnException(bool shouldThrow) {
    if (shouldThrow) {
        throw SomeException();
    }
}

TEST(ExampleTests, NonthrowingPassedTest) {
    ASSERT_NO_THROW(maybeThrowAnException(false));
}

TEST(ExampleTests, ThrowingFailedTest) {
    ASSERT_NO_THROW(maybeThrowAnException(true));
}

NANOTEST_MAIN
