#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "VectorMenu.h"

namespace {

std::string runMenu(const std::string& script) {
    std::istringstream input(script);
    std::ostringstream output;
    geometry::VectorMenu menu(input, output);
    menu.run();
    return output.str();
}

const std::string kSetVectors =
    "1\n[(0, 0, 0) -> (1, 0, 0)]\n"
    "2\n[(0, 0, 0) -> (0, 2, 0)]\n";

}

TEST(VectorMenuTest, ExitImmediately) {
    const std::string output = runMenu("0\n");
    EXPECT_NE(output.find("Вектор в трёхмерном пространстве"), std::string::npos);
}

TEST(VectorMenuTest, StopsAtEndOfInput) {
    EXPECT_NO_THROW(runMenu(""));
}

TEST(VectorMenuTest, ShowsVectorsAndLengths) {
    const std::string output = runMenu(kSetVectors + "3\n0\n");
    EXPECT_NE(output.find("A = [(0, 0, 0) -> (1, 0, 0)], |A| = 1"), std::string::npos);
    EXPECT_NE(output.find("|B| = 2"), std::string::npos);
}

TEST(VectorMenuTest, ArithmeticOperations) {
    const std::string output = runMenu(kSetVectors + "4\n5\n6\n0\n");
    EXPECT_NE(output.find("A + B = [(0, 0, 0) -> (1, 2, 0)]"), std::string::npos);
    EXPECT_NE(output.find("A - B = [(0, 0, 0) -> (1, -2, 0)]"), std::string::npos);
    EXPECT_NE(output.find("A * B = [(0, 0, 0) -> (0, 0, 2)]"), std::string::npos);
}

TEST(VectorMenuTest, NumberOperations) {
    const std::string output = runMenu(kSetVectors + "7\n3\n8\n2\n0\n");
    EXPECT_NE(output.find("A * 3 = [(0, 0, 0) -> (3, 0, 0)]"), std::string::npos);
    EXPECT_NE(output.find("A / 2 = [(0, 0, 0) -> (0.5, 0, 0)]"), std::string::npos);
}

TEST(VectorMenuTest, CosineAndComparison) {
    const std::string output = runMenu(kSetVectors + "9\n10\n0\n");
    EXPECT_NE(output.find("cos(A, B) = 0"), std::string::npos);
    EXPECT_NE(output.find("A <  B: true"), std::string::npos);
    EXPECT_NE(output.find("A >= B: false"), std::string::npos);
}

TEST(VectorMenuTest, ReportsErrorsAndContinues) {
    const std::string output = runMenu("8\n0\n9\nabc\n42\n1\nbad vector\n7\nx\n0\n");
    EXPECT_NE(output.find("Деление вектора на ноль"), std::string::npos);
    EXPECT_NE(output.find("Угол с нулевым вектором не определён"), std::string::npos);
    EXPECT_NE(output.find("введите номер пункта меню"), std::string::npos);
    EXPECT_NE(output.find("неверный формат вектора"), std::string::npos);
    EXPECT_NE(output.find("ожидалось число"), std::string::npos);
}
