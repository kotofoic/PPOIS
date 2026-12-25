#include "VectorMenu.h"

#include <istream>
#include <limits>
#include <ostream>
#include <stdexcept>

namespace geometry {

namespace {

constexpr std::size_t kExitChoice = 0;

void skipRestOfLine(std::istream& input) {
    input.clear();
    input.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

}

VectorMenu::VectorMenu(std::istream& input, std::ostream& output)
    : input_(input),
      output_(output),
      items_{{"Ввести вектор A", &VectorMenu::inputFirst},
             {"Ввести вектор B", &VectorMenu::inputSecond},
             {"Показать векторы и их длины", &VectorMenu::showVectors},
             {"A + B", &VectorMenu::showSum},
             {"A - B", &VectorMenu::showDifference},
             {"A * B (векторное произведение)", &VectorMenu::showCrossProduct},
             {"A * k (умножение на число)", &VectorMenu::showMultipliedByNumber},
             {"A / k (деление на число)", &VectorMenu::showDividedByNumber},
             {"Косинус угла между A и B", &VectorMenu::showCosine},
             {"Сравнить A и B по длине", &VectorMenu::showComparison}} {}

void VectorMenu::run() {
    std::size_t choice = kExitChoice;
    while (true) {
        printMenu();
        if (!readChoice(choice)) {
            if (input_.eof()) {
                return;
            }
            output_ << "Ошибка: введите номер пункта меню\n";
            continue;
        }
        if (choice == kExitChoice) {
            return;
        }
        try {
            (this->*items_[choice - 1].action)();
        } catch (const std::exception& error) {
            output_ << "Ошибка: " << error.what() << '\n';
        }
    }
}

void VectorMenu::printMenu() const {
    output_ << "\n===== Вектор в трёхмерном пространстве =====\n";
    for (std::size_t index = 0; index < items_.size(); ++index) {
        output_ << index + 1 << ". " << items_[index].title << '\n';
    }
    output_ << kExitChoice << ". Выход\n> ";
}

bool VectorMenu::readChoice(std::size_t& choice) {
    if (!(input_ >> choice)) {
        if (!input_.eof()) {
            skipRestOfLine(input_);
        }
        return false;
    }
    return choice <= items_.size();
}

Vector3D VectorMenu::readVector() {
    output_ << "Формат: [(x1, y1, z1) -> (x2, y2, z2)]\n> ";
    Vector3D vector;
    if (!(input_ >> vector)) {
        skipRestOfLine(input_);
        throw std::invalid_argument("неверный формат вектора");
    }
    return vector;
}

double VectorMenu::readNumber() {
    output_ << "k = ";
    double number = 0.0;
    if (!(input_ >> number)) {
        skipRestOfLine(input_);
        throw std::invalid_argument("ожидалось число");
    }
    return number;
}

void VectorMenu::inputFirst() {
    first_ = readVector();
}

void VectorMenu::inputSecond() {
    second_ = readVector();
}

void VectorMenu::showVectors() {
    output_ << "A = " << first_ << ", |A| = " << first_.length() << '\n';
    output_ << "B = " << second_ << ", |B| = " << second_.length() << '\n';
}

void VectorMenu::showSum() {
    Vector3D result = first_;
    result += second_;
    output_ << "A + B = " << result << '\n';
}

void VectorMenu::showDifference() {
    Vector3D result = first_;
    result -= second_;
    output_ << "A - B = " << result << '\n';
}

void VectorMenu::showCrossProduct() {
    Vector3D result = first_;
    result *= second_;
    output_ << "A * B = " << result << '\n';
}

void VectorMenu::showMultipliedByNumber() {
    const double factor = readNumber();
    output_ << "A * " << factor << " = " << first_ * factor << '\n';
}

void VectorMenu::showDividedByNumber() {
    const double divisor = readNumber();
    output_ << "A / " << divisor << " = " << first_ / divisor << '\n';
}

void VectorMenu::showCosine() {
    output_ << "cos(A, B) = " << first_.cosineWith(second_) << '\n';
}

void VectorMenu::showComparison() {
    output_ << "A == B: " << std::boolalpha << (first_ == second_) << '\n';
    output_ << "A <  B: " << (first_ < second_) << '\n';
    output_ << "A <= B: " << (first_ <= second_) << '\n';
    output_ << "A >  B: " << (first_ > second_) << '\n';
    output_ << "A >= B: " << (first_ >= second_) << std::noboolalpha << '\n';
}

}
