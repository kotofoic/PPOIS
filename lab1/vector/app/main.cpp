#include <iostream>

#include "VectorMenu.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    geometry::VectorMenu menu(std::cin, std::cout);
    menu.run();
    return 0;
}
