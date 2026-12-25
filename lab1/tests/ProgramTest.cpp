#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "PostMachineError.h"
#include "Program.h"

using post::Command;
using post::CommandType;
using post::PostMachineError;
using post::Program;

namespace {

Program makeProgram() {
    Program program;
    program.addRule(1, Command(CommandType::MoveRight, 2));
    program.addRule(2, Command::check(1, 3));
    program.addRule(3, Command::stop());
    return program;
}

}

TEST(ProgramTest, EmptyProgram) {
    const Program program;
    EXPECT_TRUE(program.isEmpty());
    EXPECT_EQ(program.size(), 0U);
    EXPECT_FALSE(program.hasRule(1));
}

TEST(ProgramTest, AddAndGetRules) {
    const Program program = makeProgram();
    EXPECT_EQ(program.size(), 3U);
    EXPECT_TRUE(program.hasRule(2));
    EXPECT_EQ(program.getRule(2), Command::check(1, 3));
    EXPECT_EQ(program.getRules().begin()->first, 1);
}

TEST(ProgramTest, AddRejectsDuplicateAndNonPositiveNumbers) {
    Program program = makeProgram();
    EXPECT_THROW(program.addRule(1, Command::stop()), PostMachineError);
    EXPECT_THROW(program.addRule(0, Command::stop()), PostMachineError);
    EXPECT_THROW(program.addRule(-5, Command::stop()), PostMachineError);
}

TEST(ProgramTest, RemoveRule) {
    Program program = makeProgram();
    program.removeRule(2);
    EXPECT_FALSE(program.hasRule(2));
    EXPECT_THROW(program.removeRule(2), PostMachineError);
    EXPECT_THROW(static_cast<void>(program.getRule(2)), PostMachineError);
}

TEST(ProgramTest, ClearAndEquality) {
    Program program = makeProgram();
    EXPECT_EQ(program, makeProgram());
    program.clear();
    EXPECT_TRUE(program.isEmpty());
    EXPECT_NE(program, makeProgram());
}

TEST(ProgramTest, ParseRule) {
    const auto [number, command] = Program::parseRule("  7 ? 8 9   # комментарий");
    EXPECT_EQ(number, 7);
    EXPECT_EQ(command, Command::check(8, 9));
    EXPECT_THROW(Program::parseRule("V 2"), PostMachineError);
    EXPECT_THROW(Program::parseRule("1 V 2 3"), PostMachineError);
}

TEST(ProgramTest, LoadSkipsCommentsAndBlankLines) {
    std::istringstream input("# заголовок\n\n1 R 2\n2 ? 1 3   # проверка\n   \n3 !\n");
    Program program;
    program.load(input);
    EXPECT_EQ(program, makeProgram());
}

TEST(ProgramTest, LoadReportsLineNumberAndKeepsOldRules) {
    std::istringstream input("1 R 2\n\n3 Z 4\n");
    Program program = makeProgram();
    try {
        program.load(input);
        FAIL() << "ожидалось исключение";
    } catch (const PostMachineError& error) {
        EXPECT_NE(std::string(error.what()).find("Строка 3"), std::string::npos);
    }
    EXPECT_EQ(program, makeProgram());
}

TEST(ProgramTest, LoadRejectsDuplicateNumbers) {
    std::istringstream input("1 R 2\n1 !\n");
    Program program;
    EXPECT_THROW(program.load(input), PostMachineError);
}

TEST(ProgramTest, StreamRoundTrip) {
    std::stringstream stream;
    stream << makeProgram();
    EXPECT_EQ(stream.str(), "1 R 2\n2 ? 1 3\n3 !\n");
    Program restored;
    ASSERT_TRUE(stream >> restored);
    EXPECT_EQ(restored, makeProgram());
}

TEST(ProgramTest, InvalidStreamInputSetsFailbit) {
    std::istringstream input("1 W 2\n");
    Program program;
    EXPECT_FALSE(input >> program);
}
