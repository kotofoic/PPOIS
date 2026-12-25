#include "PostMachine.h"

#include <algorithm>
#include <istream>
#include <ostream>
#include <utility>

#include "MachineFileParser.h"
#include "PostMachineError.h"

namespace post {

namespace {

constexpr Position kRenderMargin = 2;

}

std::string toString(MachineState state) {
    switch (state) {
        case MachineState::Ready:
            return "работает";
        case MachineState::Halted:
            return "остановлена";
        case MachineState::Failed:
            break;
    }
    return "ошибка";
}

PostMachine::PostMachine(Program program, Tape tape, Carriage carriage, CommandNumber startCommand)
    : program_(std::move(program)), tape_(std::move(tape)), carriage_(carriage) {
    if (program_.isEmpty()) {
        throw PostMachineError("Программа машины Поста пуста");
    }
    const CommandNumber firstNumber = program_.getRules().begin()->first;
    setCurrentCommand(startCommand == 0 ? firstNumber : startCommand);
}

const Tape& PostMachine::getTape() const {
    return tape_;
}

const Carriage& PostMachine::getCarriage() const {
    return carriage_;
}

const Program& PostMachine::getProgram() const {
    return program_;
}

CommandNumber PostMachine::getCurrentCommand() const {
    return currentCommand_;
}

MachineState PostMachine::getState() const {
    return state_;
}

std::size_t PostMachine::getStepCount() const {
    return stepCount_;
}

void PostMachine::setCell(Position position, bool marked) {
    tape_.setCell(position, marked);
}

void PostMachine::setCarriagePosition(Position position) {
    carriage_.setPosition(position);
}

void PostMachine::setCurrentCommand(CommandNumber number) {
    if (!program_.hasRule(number)) {
        throw PostMachineError("Нет команды с номером " + std::to_string(number));
    }
    currentCommand_ = number;
    state_ = MachineState::Ready;
}

void PostMachine::addRule(CommandNumber number, const Command& command) {
    program_.addRule(number, command);
}

void PostMachine::removeRule(CommandNumber number) {
    program_.removeRule(number);
}

void PostMachine::ensureReady() const {
    if (state_ != MachineState::Ready) {
        throw PostMachineError("Машина не может выполнить шаг: " + toString(state_));
    }
}

void PostMachine::fail(const std::string& message) {
    state_ = MachineState::Failed;
    throw PostMachineError(message);
}

void PostMachine::step() {
    ensureReady();
    if (!program_.hasRule(currentCommand_)) {
        fail("Переход к несуществующей команде " + std::to_string(currentCommand_));
    }
    const Command command = program_.getRule(currentCommand_);
    execute(command);
    ++stepCount_;
}

void PostMachine::execute(const Command& command) {
    switch (command.getType()) {
        case CommandType::Mark:
            executeMark(command);
            break;
        case CommandType::Erase:
            executeErase(command);
            break;
        case CommandType::MoveRight:
            ++carriage_;
            currentCommand_ = command.getNext();
            break;
        case CommandType::MoveLeft:
            --carriage_;
            currentCommand_ = command.getNext();
            break;
        case CommandType::Check:
            executeCheck(command);
            break;
        case CommandType::Stop:
            state_ = MachineState::Halted;
            break;
    }
}

void PostMachine::executeMark(const Command& command) {
    const Position position = carriage_.getPosition();
    if (tape_.isMarked(position)) {
        fail("Попытка поставить метку в отмеченную ячейку " + std::to_string(position));
    }
    tape_.setCell(position, true);
    currentCommand_ = command.getNext();
}

void PostMachine::executeErase(const Command& command) {
    const Position position = carriage_.getPosition();
    if (!tape_.isMarked(position)) {
        fail("Попытка стереть метку в пустой ячейке " + std::to_string(position));
    }
    tape_.setCell(position, false);
    currentCommand_ = command.getNext();
}

void PostMachine::executeCheck(const Command& command) {
    const bool marked = tape_.isMarked(carriage_.getPosition());
    currentCommand_ = marked ? command.getNextIfMarked() : command.getNext();
}

std::size_t PostMachine::run(std::size_t stepLimit, const StepObserver& observer) {
    std::size_t executedSteps = 0;
    while (state_ == MachineState::Ready) {
        if (executedSteps >= stepLimit) {
            fail("Превышен лимит шагов: " + std::to_string(stepLimit));
        }
        step();
        ++executedSteps;
        if (observer) {
            observer(*this);
        }
    }
    return executedSteps;
}

std::string PostMachine::renderTape() const {
    const Position head = carriage_.getPosition();
    Position from = head;
    Position to = head;
    if (!tape_.isEmpty()) {
        from = std::min(from, tape_.leftmostMark());
        to = std::max(to, tape_.rightmostMark());
    }
    from -= kRenderMargin;
    to += kRenderMargin;
    const std::string left = from < head ? tape_.render(from, head - 1) : "";
    const std::string current = tape_.render(head, head);
    const std::string right = head < to ? tape_.render(head + 1, to) : "";
    return "(с ячейки " + std::to_string(from) + ") " + left + "[" + current + "]" + right;
}

bool PostMachine::operator==(const PostMachine& other) const {
    return program_ == other.program_ && tape_ == other.tape_ && carriage_ == other.carriage_ &&
           currentCommand_ == other.currentCommand_ && state_ == other.state_;
}

bool PostMachine::operator!=(const PostMachine& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& output, const PostMachine& machine) {
    const Program& program = machine.getProgram();
    const CommandNumber current = machine.getCurrentCommand();
    output << "шаг " << machine.getStepCount() << " | команда " << current;
    if (program.hasRule(current)) {
        output << " (" << program.getRule(current) << ')';
    }
    return output << " | каретка " << machine.getCarriage() << " | лента "
                  << machine.renderTape() << " | " << toString(machine.getState());
}

std::istream& operator>>(std::istream& input, PostMachine& machine) {
    try {
        machine = MachineFileParser::parse(input);
        input.clear(std::ios::eofbit);
    } catch (const PostMachineError&) {
        input.setstate(std::ios::failbit);
    }
    return input;
}

}
