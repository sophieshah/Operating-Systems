#include "gtest/gtest.h"
#include "Divisibility.h"

//Unit tests go here
TEST(DivisibilityTest, BothPositiveAndDivide) {
 	int result = isDivisible(2,4);
	ASSERT_EQ(result, true);
}

TEST(DivisibilityTest, BothPositiveAndNotDivide) {
        int result = isDivisible(3,4);
        ASSERT_EQ(result, false);
}

TEST(DivisibilityTest, ZeroDividedByPositive) {
        int result = isDivisible(2,0);
        ASSERT_EQ(result, true);
}

TEST(DivisibilityTest, NegativePositiveAndDivide) {
        int result = isDivisible(-2,4);
        ASSERT_EQ(result, true);
}
