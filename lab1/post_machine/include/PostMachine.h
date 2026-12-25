#ifndef PPOIS_LAB1_POST_MACHINE_H
#define PPOIS_LAB1_POST_MACHINE_H

#include <cstddef>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <string>

#include "Carriage.h"
#include "Command.h"
#include "Program.h"
#include "Tape.h"

namespace post {

enum class MachineState : std::uint8_t {
    Ready,
    Halted,
    Failed
};

std::string toString(MachineState state);

/// Выполняет команды программы и хранит состояние ленты и каретки.
class PostMachine {
public:
    using StepObserver = std::function<void(const PostMachine&)>;
    static constexpr std::size_t kDefaultStepLimit = 100000;

    PostMachine() = default;
    PostMachine(Program program, Tape tape, Carriage carriage, CommandNumber startCommand = 0);

    [[nodiscard]] const Tape& getTape() const;
    [[nodiscard]] const Carriage& getCarriage() const;
    [[nodiscard]] const Program& getProgram() const;
    [[nodiscard]] CommandNumber getCurrentCommand() const;
    [[nodiscard]] MachineState getState() const;
    [[nodiscard]] std::size_t getStepCount() const;

    void setCell(Position position, bool marked);
    void setCarriagePosition(Position position);
    void setCurrentCommand(CommandNumber number);

    void addRule(CommandNumber number, const Command& command);
    void removeRule(CommandNumber number);

    void step();
    std::size_t run(std::size_t stepLimit = kDefaultStepLimit,
                    const StepObserver& observer = nullptr);

    [[nodiscard]] std::string renderTape() const;

    bool operator==(const PostMachine& other) const;
    bool operator!=(const PostMachine& other) const;

private:
    void ensureReady() const;
    void fail(const std::string& message);

    void executeMark(const Command& command);
    void executeErase(const Command& command);
    void executeCheck(const Command& command);
    void execute(const Command& command);

    Program program_;
    Tape tape_;
    Carriage carriage_;
    CommandNumber currentCommand_ = 0;
    MachineState state_ = MachineState::Halted;
    std::size_t stepCount_ = 0;
};

std::ostream& operator<<(std::ostream& output, const PostMachine& machine);
std::istream& operator>>(std::istream& input, PostMachine& machine);

}

#endif
