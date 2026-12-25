#include <gtest/gtest.h>

#include <sstream>

#include "Carriage.h"

using post::Carriage;

TEST(CarriageTest, DefaultPositionIsZero) {
    EXPECT_EQ(Carriage().getPosition(), 0);
}

TEST(CarriageTest, PrefixIncrementAndDecrement) {
    Carriage carriage(5);
    EXPECT_EQ((++carriage).getPosition(), 6);
    EXPECT_EQ((--carriage).getPosition(), 5);
}

TEST(CarriageTest, PostfixReturnsPreviousPosition) {
    Carriage carriage(5);
    EXPECT_EQ((carriage++).getPosition(), 5);
    EXPECT_EQ(carriage.getPosition(), 6);
    EXPECT_EQ((carriage--).getPosition(), 6);
    EXPECT_EQ(carriage.getPosition(), 5);
}

TEST(CarriageTest, SetPositionAndEquality) {
    Carriage carriage;
    carriage.setPosition(-7);
    EXPECT_EQ(carriage, Carriage(-7));
    EXPECT_NE(carriage, Carriage(7));
}

TEST(CarriageTest, StreamRoundTrip) {
    std::stringstream stream;
    stream << Carriage(42);
    Carriage restored;
    ASSERT_TRUE(stream >> restored);
    EXPECT_EQ(restored, Carriage(42));

    std::istringstream invalid("abc");
    EXPECT_FALSE(invalid >> restored);
    EXPECT_EQ(restored, Carriage(42));
}
