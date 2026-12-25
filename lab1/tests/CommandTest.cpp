#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "Command.h"
#include "PostMachineError.h"

using post::Command;
using post::CommandType;
using post::PostMachineError;

namespace {

Command parse(const std::string& text) {
    std::istringstream input(text);
    Command command;
    input >> command;
    return command;
}

std::string print(const Command& command) {
    std::ostringstream output;
    output << command;
    return output.str();
}

}

TEST(CommandTest, DefaultIsStop) {
    const Command command;
    EXPECT_EQ(command.getType(), CommandType::Stop);
    EXPECT_EQ(command, Command::stop());
}

TEST(CommandTest, SingleJumpCommands) {
    const Command mark(CommandType::Mark, 3);
    EXPECT_EQ(mark.getType(), CommandType::Mark);
    EXPECT_EQ(mark.getNext(), 3);
    EXPECT_EQ(mark.getMnemonic(), "V");
    EXPECT_EQ(Command(CommandType::Erase, 1).getMnemonic(), "X");
    EXPECT_EQ(Command(CommandType::MoveRight, 1).getMnemonic(), "R");
    EXPECT_EQ(Command(CommandType::MoveLeft, 1).getMnemonic(), "L");
}

TEST(CommandTest, CheckAndStopCannotBeBuiltWithOneJump) {
    EXPECT_THROW(Command(CommandType::Check, 1), PostMachineError);
    EXPECT_THROW(Command(CommandType::Stop, 1), PostMachineError);
}

TEST(CommandTest, CheckHasTwoJumps) {
    const Command check = Command::check(4, 7);
    EXPECT_EQ(check.getType(), CommandType::Check);
    EXPECT_EQ(check.getNext(), 4);
    EXPECT_EQ(check.getNextIfMarked(), 7);
    EXPECT_EQ(check.getMnemonic(), "?");
    EXPECT_EQ(Command::stop().getMnemonic(), "!");
}

TEST(CommandTest, Equality) {
    EXPECT_EQ(Command(CommandType::Mark, 2), Command(CommandType::Mark, 2));
    EXPECT_NE(Command(CommandType::Mark, 2), Command(CommandType::Mark, 3));
    EXPECT_NE(Command(CommandType::Mark, 2), Command(CommandType::Erase, 2));
    EXPECT_NE(Command::check(1, 2), Command::check(1, 3));
}

TEST(CommandTest, WritesToStream) {
    EXPECT_EQ(print(Command(CommandType::MoveLeft, 5)), "L 5");
    EXPECT_EQ(print(Command::check(2, 3)), "? 2 3");
    EXPECT_EQ(print(Command::stop()), "!");
}

TEST(CommandTest, ReadsAllMnemonicsAndAliases) {
    EXPECT_EQ(parse("V 2"), Command(CommandType::Mark, 2));
    EXPECT_EQ(parse("X 2"), Command(CommandType::Erase, 2));
    EXPECT_EQ(parse("R 2"), Command(CommandType::MoveRight, 2));
    EXPECT_EQ(parse("-> 2"), Command(CommandType::MoveRight, 2));
    EXPECT_EQ(parse("L 2"), Command(CommandType::MoveLeft, 2));
    EXPECT_EQ(parse("<- 2"), Command(CommandType::MoveLeft, 2));
    EXPECT_EQ(parse("? 3 4"), Command::check(3, 4));
    EXPECT_EQ(parse("!"), Command::stop());
}

TEST(CommandTest, InvalidInputSetsFailbit) {
    const char* invalidInputs[] = {"Q 1", "V", "? 1", ""};
    for (const char* text : invalidInputs) {
        std::istringstream input(text);
        Command command(CommandType::Mark, 9);
        EXPECT_FALSE(input >> command) << text;
        EXPECT_EQ(command, Command(CommandType::Mark, 9)) << text;
    }
}
