#include "PostMachineCli.h"

#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <utility>

#include "MachineFileParser.h"
#include "PostMachineError.h"

namespace post {

namespace {

const std::string kLogFlag = "-log";
const std::string kInteractiveFlag = "-i";
const std::string kExitChoice = "0";

}

PostMachineCli::PostMachineCli(std::vector<std::string> arguments, std::istream& input,
                               std::ostream& output)
    : arguments_(std::move(arguments)),
      input_(input),
      output_(output),
      items_{{"Показать состояние машины", &PostMachineCli::showState},
             {"Показать правила", &PostMachineCli::showRules},
             {"Добавить правило", &PostMachineCli::addRule},
             {"Удалить правило", &PostMachineCli::removeRule},
             {"Изменить ячейку ленты", &PostMachineCli::changeCell},
             {"Переставить каретку", &PostMachineCli::moveCarriage},
             {"Выполнить один шаг", &PostMachineCli::makeStep},
             {"Выполнить программу до конца", &PostMachineCli::runProgram},
             {"Начать заново с команды N", &PostMachineCli::restartFromCommand}} {}

int PostMachineCli::run() {
    if (!parseArguments()) {
        printUsage();
        return kExitUsageError;
    }
    try {
        machine_ = MachineFileParser::parseFile(filePath_);
    } catch (const PostMachineError& error) {
        output_ << "Ошибка загрузки: " << error.what() << '\n';
        return kExitUsageError;
    }
    output_ << "Начальное состояние: " << machine_ << '\n';
    return interactive_ ? runInteractive() : runToEnd();
}

bool PostMachineCli::parseArguments() {
    for (const std::string& argument : arguments_) {
        if (argument == kLogFlag) {
            logEnabled_ = true;
        } else if (argument == kInteractiveFlag) {
            interactive_ = true;
        } else if (filePath_.empty() && !argument.empty() && argument.front() != '-') {
            filePath_ = argument;
        } else {
            return false;
        }
    }
    return !filePath_.empty();
}

void PostMachineCli::printUsage() const {
    output_ << "Использование: post_machine <файл> [" << kLogFlag << "] [" << kInteractiveFlag
            << "]\n  " << kLogFlag << "  выводить состояние машины после каждого шага\n  "
            << kInteractiveFlag << "    интерактивное меню (правила, лента, пошаговое выполнение)\n";
}

void PostMachineCli::printLogLine(const PostMachine& machine) const {
    output_ << machine << '\n';
}

int PostMachineCli::runToEnd() {
    try {
        runProgram();
    } catch (const PostMachineError& error) {
        output_ << "Ошибка выполнения: " << error.what() << '\n';
        return kExitRuntimeError;
    }
    return kExitSuccess;
}

int PostMachineCli::runInteractive() {
    while (true) {
        printMenu();
        const std::string choice = readLine("> ");
        if (choice == kExitChoice || !input_) {
            return kExitSuccess;
        }
        std::size_t index = 0;
        if (!selectItem(choice, index)) {
            output_ << "Ошибка: нет такого пункта меню\n";
            continue;
        }
        try {
            (this->*items_[index].action)();
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

bool PostMachineCli::selectItem(const std::string& choice, std::size_t& index) const {
    std::istringstream stream(choice);
    std::size_t number = 0;
    if (!(stream >> number) || number == 0 || number > items_.size()) {
        return false;
    }
    index = number - 1;
    return true;
}

void PostMachineCli::printMenu() const {
    output_ << "\n===== Машина Поста =====\n";
    for (std::size_t index = 0; index < items_.size(); ++index) {
        output_ << index + 1 << ". " << items_[index].title << '\n';
    }
    output_ << kExitChoice << ". Выход\n";
}

std::string PostMachineCli::readLine(const std::string& prompt) {
    output_ << prompt;
    std::string line;
    std::getline(input_, line);
    return line;
}

long long PostMachineCli::readInteger(const std::string& prompt) {
    std::istringstream stream(readLine(prompt));
    long long value = 0;
    std::string rest;
    if (!(stream >> value) || (stream >> rest)) {
        throw std::invalid_argument("ожидалось целое число");
    }
    return value;
}

void PostMachineCli::showState() {
    output_ << machine_ << '\n';
}

void PostMachineCli::showRules() {
    output_ << machine_.getProgram();
}

void PostMachineCli::addRule() {
    const std::string line = readLine("Правило (например '5 ? 6 7' или '6 !'): ");
    const auto [number, command] = Program::parseRule(line);
    machine_.addRule(number, command);
    output_ << "Добавлено: " << number << ' ' << command << '\n';
}

void PostMachineCli::removeRule() {
    const auto number = static_cast<CommandNumber>(readInteger("Номер правила: "));
    machine_.removeRule(number);
    output_ << "Правило " << number << " удалено\n";
}

void PostMachineCli::changeCell() {
    const Position position = readInteger("Номер ячейки: ");
    const bool marked = readInteger("Значение (0 или 1): ") != 0;
    machine_.setCell(position, marked);
    output_ << "Лента: " << machine_.renderTape() << '\n';
}

void PostMachineCli::moveCarriage() {
    machine_.setCarriagePosition(readInteger("Новая позиция каретки: "));
    output_ << "Лента: " << machine_.renderTape() << '\n';
}

void PostMachineCli::makeStep() {
    machine_.step();
    output_ << machine_ << '\n';
}

void PostMachineCli::runProgram() {
    PostMachine::StepObserver observer;
    if (logEnabled_) {
        observer = [this](const PostMachine& machine) { printLogLine(machine); };
    }
    const std::size_t steps = machine_.run(PostMachine::kDefaultStepLimit, observer);
    output_ << "Выполнено шагов: " << steps << '\n';
    output_ << "Итог: " << machine_ << '\n';
}

void PostMachineCli::restartFromCommand() {
    const auto number = static_cast<CommandNumber>(readInteger("Номер команды: "));
    machine_.setCurrentCommand(number);
    output_ << machine_ << '\n';
}

}
