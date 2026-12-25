#ifndef PPOIS_LAB1_POST_MACHINE_CLI_H
#define PPOIS_LAB1_POST_MACHINE_CLI_H

#include <iosfwd>
#include <string>
#include <vector>

#include "PostMachine.h"

namespace post {

class PostMachineCli {
public:
    static constexpr int kExitSuccess = 0;
    static constexpr int kExitUsageError = 1;
    static constexpr int kExitRuntimeError = 2;

    PostMachineCli(std::vector<std::string> arguments, std::istream& input, std::ostream& output);

    int run();

private:
    using Action = void (PostMachineCli::*)();

    struct MenuItem {
        std::string title;
        Action action;
    };

    bool parseArguments();
    void printUsage() const;
    void printLogLine(const PostMachine& machine) const;
    int runToEnd();
    int runInteractive();

    void printMenu() const;
    bool selectItem(const std::string& choice, std::size_t& index) const;
    std::string readLine(const std::string& prompt);
    long long readInteger(const std::string& prompt);

    void showState();
    void showRules();

    void addRule();
    void removeRule();
    void changeCell();
    void moveCarriage();
    void makeStep();
    void runProgram();
    void restartFromCommand();

    std::vector<std::string> arguments_;

    std::istream& input_;
    std::ostream& output_;
    std::string filePath_;
    bool logEnabled_ = false;
    bool interactive_ = false;
    PostMachine machine_;
    std::vector<MenuItem> items_;
};

}

#endif
