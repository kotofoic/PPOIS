#ifndef PPOIS_LAB1_COMMAND_H
#define PPOIS_LAB1_COMMAND_H

#include <cstdint>
#include <iosfwd>
#include <string>

namespace post {

using CommandNumber = int;

enum class CommandType : std::uint8_t {
    Mark,
    Erase,
    MoveRight,
    MoveLeft,
    Check,
    Stop
};

class Command {
public:
    Command() = default;
    Command(CommandType type, CommandNumber next);
    static Command check(CommandNumber nextIfEmpty, CommandNumber nextIfMarked);
    static Command stop();

    [[nodiscard]] CommandType getType() const;
    [[nodiscard]] CommandNumber getNext() const;
    [[nodiscard]] CommandNumber getNextIfMarked() const;
    [[nodiscard]] std::string getMnemonic() const;

    bool operator==(const Command& other) const;
    bool operator!=(const Command& other) const;

private:
    CommandType type_ = CommandType::Stop;
    CommandNumber next_ = 0;
    CommandNumber nextIfMarked_ = 0;
};

std::ostream& operator<<(std::ostream& output, const Command& command);
std::istream& operator>>(std::istream& input, Command& command);

}

#endif
