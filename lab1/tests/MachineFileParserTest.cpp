#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "MachineFileParser.h"
#include "PostMachineError.h"

using post::Carriage;
using post::MachineFileParser;
using post::MachineState;
using post::PostMachine;
using post::PostMachineError;
using post::Tape;

namespace {

PostMachine parseText(const std::string& text) {
    std::istringstream input(text);
    return MachineFileParser::parse(input);
}

const std::string kExamplesDir = LAB1_EXAMPLES_DIR;

}

TEST(MachineFileParserTest, ParsesFullHeader) {
    const PostMachine machine = parseText(
        "# комментарий\n"
        "TAPE -1 101   # лента\n"
        "HEAD 4\n"
        "START 2\n"
        "PROGRAM\n"
        "1 !\n"
        "2 R 1\n");
    EXPECT_EQ(machine.getTape(), Tape(-1, "101"));
    EXPECT_EQ(machine.getCarriage(), Carriage(4));
    EXPECT_EQ(machine.getCurrentCommand(), 2);
    EXPECT_EQ(machine.getProgram().size(), 2U);
}

TEST(MachineFileParserTest, HeaderLinesAreOptional) {
    const PostMachine machine = parseText("PROGRAM\n3 !\n");
    EXPECT_TRUE(machine.getTape().isEmpty());
    EXPECT_EQ(machine.getCarriage(), Carriage(0));
    EXPECT_EQ(machine.getCurrentCommand(), 3);
}

TEST(MachineFileParserTest, RejectsBrokenFiles) {
    const char* brokenFiles[] = {
        "TAPE 0 1\n",
        "FOO 1\nPROGRAM\n1 !\n",
        "HEAD x\nPROGRAM\n1 !\n",
        "HEAD 1 2\nPROGRAM\n1 !\n",
        "TAPE 0 1a\nPROGRAM\n1 !\n",
        "PROGRAM\n",
        "PROGRAM\n1 V\n",
        "START 5\nPROGRAM\n1 !\n"};
    for (const char* text : brokenFiles) {
        EXPECT_THROW(parseText(text), PostMachineError) << text;
    }
}

TEST(MachineFileParserTest, MissingFileThrows) {
    EXPECT_THROW(MachineFileParser::parseFile("no_such_file.txt"), PostMachineError);
}

TEST(MachineFileParserTest, ExampleAdditionWorks) {
    PostMachine machine = MachineFileParser::parseFile(kExamplesDir + "/addition.txt");
    machine.run();
    EXPECT_EQ(machine.getState(), MachineState::Halted);
    EXPECT_EQ(machine.getTape(), Tape(0, "11111"));
}

TEST(MachineFileParserTest, ExampleIncrementWorks) {
    PostMachine machine = MachineFileParser::parseFile(kExamplesDir + "/increment.txt");
    machine.run();
    EXPECT_EQ(machine.getTape(), Tape(2, "1111"));
}

TEST(MachineFileParserTest, ExampleErrorFails) {
    PostMachine machine = MachineFileParser::parseFile(kExamplesDir + "/error_mark.txt");
    EXPECT_THROW(machine.run(), PostMachineError);
}
