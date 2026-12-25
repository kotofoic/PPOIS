#include <iostream>
#include <string>
#include <vector>

#include "PostMachineCli.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    const std::vector<std::string> arguments(argv + 1, argv + argc);
    post::PostMachineCli cli(arguments, std::cin, std::cout);
    return cli.run();
}
