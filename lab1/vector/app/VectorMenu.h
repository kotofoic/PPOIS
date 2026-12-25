#ifndef PPOIS_LAB1_VECTOR_MENU_H
#define PPOIS_LAB1_VECTOR_MENU_H

#include <iosfwd>
#include <string>
#include <vector>

#include "Vector3D.h"

namespace geometry {

class VectorMenu {
public:
    VectorMenu(std::istream& input, std::ostream& output);
    void run();

private:
    using Action = void (VectorMenu::*)();

    struct MenuItem {
        std::string title;
        Action action;
    };

    void printMenu() const;
    bool readChoice(std::size_t& choice);
    Vector3D readVector();
    double readNumber();

    void inputFirst();
    void inputSecond();
    void showVectors();
    void showSum();
    void showDifference();
    void showCrossProduct();
    void showMultipliedByNumber();
    void showDividedByNumber();
    void showCosine();
    void showComparison();

    std::istream& input_;
    std::ostream& output_;
    Vector3D first_;
    Vector3D second_;
    std::vector<MenuItem> items_;
};

}

#endif
