#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "PostMachineError.h"
#include "Tape.h"

using post::PostMachineError;
using post::Tape;

TEST(TapeTest, NewTapeIsEmpty) {
    const Tape tape;
    EXPECT_TRUE(tape.isEmpty());
    EXPECT_EQ(tape.markedCount(), 0U);
    EXPECT_FALSE(tape.isMarked(0));
    EXPECT_EQ(tape.leftmostMark(), 0);
    EXPECT_EQ(tape.rightmostMark(), 0);
}

TEST(TapeTest, BuildsFromString) {
    const Tape tape(-2, "1011");
    EXPECT_TRUE(tape.isMarked(-2));
    EXPECT_FALSE(tape.isMarked(-1));
    EXPECT_TRUE(tape.isMarked(0));
    EXPECT_TRUE(tape.isMarked(1));
    EXPECT_EQ(tape.markedCount(), 3U);
    EXPECT_EQ(tape.leftmostMark(), -2);
    EXPECT_EQ(tape.rightmostMark(), 1);
}

TEST(TapeTest, RejectsInvalidSymbols) {
    EXPECT_THROW(Tape(0, "10a1"), PostMachineError);
}

TEST(TapeTest, SetCellAndClear) {
    Tape tape;
    tape.setCell(100, true);
    tape.setCell(-100, true);
    EXPECT_TRUE(tape.isMarked(100));
    tape.setCell(100, false);
    EXPECT_FALSE(tape.isMarked(100));
    EXPECT_EQ(tape.markedCount(), 1U);
    tape.clear();
    EXPECT_TRUE(tape.isEmpty());
}

TEST(TapeTest, RendersRange) {
    const Tape tape(0, "101");
    EXPECT_EQ(tape.render(-1, 3), "01010");
    EXPECT_THROW(static_cast<void>(tape.render(3, 1)), std::invalid_argument);
}

TEST(TapeTest, EqualityComparesContent) {
    const Tape first(0, "0110");
    const Tape second(1, "11");
    EXPECT_EQ(first, second);
    EXPECT_NE(first, Tape(0, "1"));
}

TEST(TapeTest, StreamRoundTrip) {
    const Tape original(-3, "1101");
    std::stringstream stream;
    stream << original;
    EXPECT_EQ(stream.str(), "-3 1101");
    Tape restored;
    ASSERT_TRUE(stream >> restored);
    EXPECT_EQ(restored, original);
}

TEST(TapeTest, EmptyTapeIsWrittenAsZero) {
    std::ostringstream output;
    output << Tape();
    EXPECT_EQ(output.str(), "0 0");
}

TEST(TapeTest, InvalidStreamInputSetsFailbit) {
    std::istringstream badSymbols("0 12");
    std::istringstream missingCells("5");
    Tape tape(0, "1");
    EXPECT_FALSE(badSymbols >> tape);
    EXPECT_FALSE(missingCells >> tape);
    EXPECT_EQ(tape, Tape(0, "1"));
}
