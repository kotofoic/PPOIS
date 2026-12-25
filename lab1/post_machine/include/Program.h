#ifndef PPOIS_LAB1_PROGRAM_H
#define PPOIS_LAB1_PROGRAM_H

#include <iosfwd>
#include <map>
#include <string>
#include <utility>

#include "Command.h"

namespace post {

class Program {
public:
    using RuleTable = std::map<CommandNumber, Command>;

    void addRule(CommandNumber number, const Command& command);
    void removeRule(CommandNumber number);

    [[nodiscard]] const Command& getRule(CommandNumber number) const;
    [[nodiscard]] bool hasRule(CommandNumber number) const;
    [[nodiscard]] const RuleTable& getRules() const;
    [[nodiscard]] std::size_t size() const;
    [[nodiscard]] bool isEmpty() const;
    void clear();

    void load(std::istream& input);
    static std::pair<CommandNumber, Command> parseRule(const std::string& line);

    bool operator==(const Program& other) const;
    bool operator!=(const Program& other) const;

private:
    RuleTable rules_;
};

std::ostream& operator<<(std::ostream& output, const Program& program);
std::istream& operator>>(std::istream& input, Program& program);

}

#endif
