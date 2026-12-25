#include "Command.h"

#include <istream>
#include <map>
#include <ostream>

#include "PostMachineError.h"

namespace post {

namespace {

const std::map<std::string, CommandType>& mnemonicTable() {
    static const std::map<std::string, CommandType> table{
        {"V", CommandType::Mark},      {"X", CommandType::Erase},
        {"R", CommandType::MoveRight}, {"->", CommandType::MoveRight},
        {"L", CommandType::MoveLeft},  {"<-", CommandType::MoveLeft},
        {"?", CommandType::Check},     {"!", CommandType::Stop}};
    return table;
}

}

Command::Command(CommandType type, CommandNumber next) : type_(type), next_(next) {
    if (type == CommandType::Check || type == CommandType::Stop) {
        throw PostMachineError("Команды ? и ! создаются через check() и stop()");
    }
}

Command Command::check(CommandNumber nextIfEmpty, CommandNumber nextIfMarked) {
    Command command;
    command.type_ = CommandType::Check;
    command.next_ = nextIfEmpty;
    command.nextIfMarked_ = nextIfMarked;
    return command;
}

Command Command::stop() {
    return Command{};
}

CommandType Command::getType() const {
    return type_;
}

CommandNumber Command::getNext() const {
    return next_;
}

CommandNumber Command::getNextIfMarked() const {
    return nextIfMarked_;
}

std::string Command::getMnemonic() const {
    switch (type_) {
        case CommandType::Mark:
            return "V";
        case CommandType::Erase:
            return "X";
        case CommandType::MoveRight:
            return "R";
        case CommandType::MoveLeft:
            return "L";
        case CommandType::Check:
            return "?";
        case CommandType::Stop:
            break;
    }
    return "!";
}

bool Command::operator==(const Command& other) const {
    return type_ == other.type_ && next_ == other.next_ && nextIfMarked_ == other.nextIfMarked_;
}

bool Command::operator!=(const Command& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& output, const Command& command) {
    output << command.getMnemonic();
    if (command.getType() == CommandType::Stop) {
        return output;
    }
    output << ' ' << command.getNext();
    if (command.getType() == CommandType::Check) {
        output << ' ' << command.getNextIfMarked();
    }
    return output;
}

std::istream& operator>>(std::istream& input, Command& command) {
    std::string mnemonic;
    if (!(input >> mnemonic)) {
        return input;
    }
    const auto found = mnemonicTable().find(mnemonic);
    if (found == mnemonicTable().end()) {
        input.setstate(std::ios::failbit);
        return input;
    }
    const CommandType type = found->second;
    CommandNumber next = 0;
    CommandNumber nextIfMarked = 0;
    if (type == CommandType::Stop) {
        command = Command::stop();
    } else if (type == CommandType::Check) {
        if (input >> next >> nextIfMarked) {
            command = Command::check(next, nextIfMarked);
        }
    } else if (input >> next) {
        command = Command(type, next);
    }
    return input;
}

}
