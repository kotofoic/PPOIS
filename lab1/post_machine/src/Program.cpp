#include "Program.h"

#include <istream>
#include <ostream>
#include <sstream>

#include "PostMachineError.h"
#include "TextUtils.h"

namespace post {

void Program::addRule(CommandNumber number, const Command& command) {
    if (number <= 0) {
        throw PostMachineError("Номер команды должен быть положительным: " + std::to_string(number));
    }
    if (hasRule(number)) {
        throw PostMachineError("Команда с номером " + std::to_string(number) + " уже есть");
    }
    rules_.emplace(number, command);
}

void Program::removeRule(CommandNumber number) {
    if (rules_.erase(number) == 0) {
        throw PostMachineError("Нет команды с номером " + std::to_string(number));
    }
}

const Command& Program::getRule(CommandNumber number) const {
    const auto found = rules_.find(number);
    if (found == rules_.end()) {
        throw PostMachineError("Нет команды с номером " + std::to_string(number));
    }
    return found->second;
}

bool Program::hasRule(CommandNumber number) const {
    return rules_.count(number) != 0;
}

const Program::RuleTable& Program::getRules() const {
    return rules_;
}

std::size_t Program::size() const {
    return rules_.size();
}

bool Program::isEmpty() const {
    return rules_.empty();
}

void Program::clear() {
    rules_.clear();
}

std::pair<CommandNumber, Command> Program::parseRule(const std::string& line) {
    std::istringstream stream(text::stripComment(line));
    CommandNumber number = 0;
    Command command;
    if (!(stream >> number >> command)) {
        throw PostMachineError("Некорректное правило: '" + line + "'");
    }
    std::string rest;
    std::getline(stream, rest);
    if (!text::isBlank(rest)) {
        throw PostMachineError("Лишний текст в правиле: '" + line + "'");
    }
    return {number, command};
}

void Program::load(std::istream& input) {
    Program loaded;
    std::string line;
    int lineNumber = 0;
    while (std::getline(input, line)) {
        ++lineNumber;
        if (text::isBlank(text::stripComment(line))) {
            continue;
        }
        try {
            const auto [number, command] = parseRule(line);
            loaded.addRule(number, command);
        } catch (const PostMachineError& error) {
            throw PostMachineError("Строка " + std::to_string(lineNumber) + ": " + error.what());
        }
    }
    rules_ = std::move(loaded.rules_);
}

bool Program::operator==(const Program& other) const {
    return rules_ == other.rules_;
}

bool Program::operator!=(const Program& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& output, const Program& program) {
    for (const auto& [number, command] : program.getRules()) {
        output << number << ' ' << command << '\n';
    }
    return output;
}

std::istream& operator>>(std::istream& input, Program& program) {
    try {
        program.load(input);
        input.clear(std::ios::eofbit);
    } catch (const PostMachineError&) {
        input.setstate(std::ios::failbit);
    }
    return input;
}

}
