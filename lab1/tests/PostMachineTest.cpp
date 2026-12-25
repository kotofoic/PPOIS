#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <vector>

#include "PostMachine.h"
#include "PostMachineError.h"

using post::Carriage;
using post::Command;
using post::CommandType;
using post::MachineState;
using post::PostMachine;
using post::PostMachineError;
using post::Program;
using post::Tape;

namespace {

Program additionProgram() {
    Program program;
    program.addRule(1, Command(CommandType::MoveRight, 2));
    program.addRule(2, Command::check(3, 1));
    program.addRule(3, Command(CommandType::Mark, 4));
    program.addRule(4, Command(CommandType::MoveRight, 5));
    program.addRule(5, Command::check(6, 4));
    program.addRule(6, Command(CommandType::MoveLeft, 7));
    program.addRule(7, Command(CommandType::Erase, 8));
    program.addRule(8, Command::stop());
    return program;
}

Program singleCommand(const Command& command) {
    Program program;
    program.addRule(1, command);
    program.addRule(2, Command::stop());
    return program;
}

}

TEST(PostMachineTest, DefaultMachineCannotStep) {
    PostMachine machine;
    EXPECT_EQ(machine.getState(), MachineState::Halted);
    EXPECT_THROW(machine.step(), PostMachineError);
}

TEST(PostMachineTest, ConstructorStartsFromSmallestNumber) {
    const PostMachine machine(additionProgram(), Tape(0, "111011"), Carriage(0));
    EXPECT_EQ(machine.getCurrentCommand(), 1);
    EXPECT_EQ(machine.getState(), MachineState::Ready);
    EXPECT_EQ(machine.getStepCount(), 0U);
}

TEST(PostMachineTest, ConstructorValidatesProgramAndStart) {
    EXPECT_THROW(PostMachine(Program(), Tape(), Carriage()), PostMachineError);
    EXPECT_THROW(PostMachine(additionProgram(), Tape(), Carriage(), 99), PostMachineError);
    const PostMachine fromFive(additionProgram(), Tape(), Carriage(), 5);
    EXPECT_EQ(fromFive.getCurrentCommand(), 5);
}

TEST(PostMachineTest, RunsAddition) {
    PostMachine machine(additionProgram(), Tape(0, "111011"), Carriage(0));
    const std::size_t steps = machine.run();
    EXPECT_EQ(machine.getState(), MachineState::Halted);
    EXPECT_EQ(machine.getTape(), Tape(0, "11111"));
    EXPECT_EQ(steps, machine.getStepCount());
    EXPECT_GT(steps, 0U);
}

TEST(PostMachineTest, ObserverIsCalledAfterEveryStep) {
    PostMachine machine(additionProgram(), Tape(0, "1011"), Carriage(0));
    std::vector<std::size_t> observedSteps;
    machine.run(PostMachine::kDefaultStepLimit,
                [&observedSteps](const PostMachine& current) {
                    observedSteps.push_back(current.getStepCount());
                });
    ASSERT_EQ(observedSteps.size(), machine.getStepCount());
    EXPECT_EQ(observedSteps.front(), 1U);
    EXPECT_EQ(observedSteps.back(), machine.getStepCount());
}

TEST(PostMachineTest, SingleStepsMoveCarriage) {
    Program program;
    program.addRule(1, Command(CommandType::MoveRight, 2));
    program.addRule(2, Command(CommandType::MoveLeft, 3));
    program.addRule(3, Command(CommandType::MoveLeft, 4));
    program.addRule(4, Command::stop());
    PostMachine machine(program, Tape(), Carriage(0));
    machine.step();
    EXPECT_EQ(machine.getCarriage(), Carriage(1));
    machine.step();
    machine.step();
    EXPECT_EQ(machine.getCarriage(), Carriage(-1));
    machine.step();
    EXPECT_EQ(machine.getState(), MachineState::Halted);
    EXPECT_THROW(machine.step(), PostMachineError);
}

TEST(PostMachineTest, MarkingMarkedCellFails) {
    PostMachine machine(singleCommand(Command(CommandType::Mark, 2)), Tape(0, "1"), Carriage(0));
    EXPECT_THROW(machine.step(), PostMachineError);
    EXPECT_EQ(machine.getState(), MachineState::Failed);
}

TEST(PostMachineTest, ErasingEmptyCellFails) {
    PostMachine machine(singleCommand(Command(CommandType::Erase, 2)), Tape(), Carriage(0));
    EXPECT_THROW(machine.run(), PostMachineError);
    EXPECT_EQ(machine.getState(), MachineState::Failed);
}

TEST(PostMachineTest, JumpToMissingCommandFails) {
    PostMachine machine(singleCommand(Command(CommandType::MoveRight, 42)), Tape(), Carriage());
    EXPECT_THROW(machine.run(), PostMachineError);
    EXPECT_EQ(machine.getState(), MachineState::Failed);
}

TEST(PostMachineTest, StepLimitStopsInfiniteLoop) {
    Program program;
    program.addRule(1, Command(CommandType::MoveRight, 1));
    PostMachine machine(program, Tape(), Carriage());
    const std::size_t stepLimit = 10;
    EXPECT_THROW(machine.run(stepLimit), PostMachineError);
    EXPECT_EQ(machine.getStepCount(), stepLimit);
}

TEST(PostMachineTest, EditTapeCarriageAndRules) {
    PostMachine machine(singleCommand(Command(CommandType::Erase, 2)), Tape(), Carriage());
    machine.setCell(5, true);
    machine.setCarriagePosition(5);
    machine.addRule(3, Command::stop());
    machine.removeRule(3);
    EXPECT_FALSE(machine.getProgram().hasRule(3));
    machine.run();
    EXPECT_TRUE(machine.getTape().isEmpty());
    machine.setCurrentCommand(1);
    EXPECT_EQ(machine.getState(), MachineState::Ready);
    EXPECT_THROW(machine.setCurrentCommand(77), PostMachineError);
}

TEST(PostMachineTest, RenderTapeMarksCarriage) {
    const PostMachine machine(additionProgram(), Tape(0, "101"), Carriage(1));
    EXPECT_EQ(machine.renderTape(), "(с ячейки -2) 001[0]100");
    const PostMachine emptyTape(additionProgram(), Tape(), Carriage(3));
    EXPECT_EQ(emptyTape.renderTape(), "(с ячейки 1) 00[0]00");
}

TEST(PostMachineTest, WritesStateToStream) {
    const PostMachine machine(additionProgram(), Tape(0, "1"), Carriage(0));
    std::ostringstream output;
    output << machine;
    EXPECT_EQ(output.str(),
              "шаг 0 | команда 1 (R 2) | каретка 0 | лента (с ячейки -2) 00[1]00 | работает");
}

TEST(PostMachineTest, WritesFailedStateWithoutMissingCommand) {
    PostMachine machine(singleCommand(Command(CommandType::MoveRight, 9)), Tape(), Carriage());
    EXPECT_THROW(machine.run(), PostMachineError);
    std::ostringstream output;
    output << machine;
    EXPECT_NE(output.str().find("команда 9 | каретка 1"), std::string::npos);
    EXPECT_NE(output.str().find("ошибка"), std::string::npos);
}

TEST(PostMachineTest, StateNames) {
    EXPECT_EQ(post::toString(MachineState::Ready), "работает");
    EXPECT_EQ(post::toString(MachineState::Halted), "остановлена");
    EXPECT_EQ(post::toString(MachineState::Failed), "ошибка");
}

TEST(PostMachineTest, EqualityAndCopy) {
    PostMachine first(additionProgram(), Tape(0, "11011"), Carriage(0));
    const PostMachine copy(first);
    EXPECT_EQ(first, copy);
    first.step();
    EXPECT_NE(first, copy);
}

TEST(PostMachineTest, ReadsFromStream) {
    std::istringstream input("TAPE 0 1011\nHEAD 0\nPROGRAM\n1 R 2\n2 ? 3 1\n3 !\n");
    PostMachine machine;
    ASSERT_TRUE(input >> machine);
    EXPECT_EQ(machine.getProgram().size(), 3U);

    std::istringstream invalid("TAPE 0 1\n");
    EXPECT_FALSE(invalid >> machine);
}
