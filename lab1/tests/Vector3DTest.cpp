#include <gtest/gtest.h>

#include <cmath>
#include <sstream>
#include <stdexcept>

#include "Vector3D.h"

using geometry::Point3D;
using geometry::Vector3D;

namespace {

constexpr double kTolerance = 1e-9;

void expectComponents(const Vector3D& vector, double x, double y, double z) {
    const Point3D components = vector.getComponents();
    EXPECT_NEAR(components.x, x, kTolerance);
    EXPECT_NEAR(components.y, y, kTolerance);
    EXPECT_NEAR(components.z, z, kTolerance);
}

}

TEST(Vector3DTest, DefaultIsZeroVectorAtOrigin) {
    const Vector3D vector;
    EXPECT_EQ(vector.getBegin(), (Point3D{0, 0, 0}));
    EXPECT_EQ(vector.getEnd(), (Point3D{0, 0, 0}));
    EXPECT_DOUBLE_EQ(vector.length(), 0.0);
}

TEST(Vector3DTest, StoresEndPoints) {
    const Vector3D vector(Point3D{1, 2, 3}, Point3D{4, 6, 3});
    EXPECT_EQ(vector.getBegin(), (Point3D{1, 2, 3}));
    EXPECT_EQ(vector.getEnd(), (Point3D{4, 6, 3}));
    expectComponents(vector, 3, 4, 0);
    EXPECT_DOUBLE_EQ(vector.length(), 5.0);
}

TEST(Vector3DTest, CoordinateConstructorStartsAtOrigin) {
    const Vector3D vector(1, 2, 2);
    EXPECT_EQ(vector.getBegin(), (Point3D{0, 0, 0}));
    EXPECT_DOUBLE_EQ(vector.length(), 3.0);
}

TEST(Vector3DTest, CopyConstructorAndAssignmentMakeIndependentCopies) {
    Vector3D original(1, 2, 3);
    const Vector3D copy(original);
    Vector3D assigned;
    assigned = original;
    original *= 2.0;
    EXPECT_EQ(copy, Vector3D(1, 2, 3));
    EXPECT_EQ(assigned, Vector3D(1, 2, 3));
    EXPECT_NE(original, copy);
}

TEST(Vector3DTest, AdditionKeepsBeginOfLeftOperand) {
    const Vector3D first(Point3D{1, 1, 1}, Point3D{2, 3, 4});
    const Vector3D second(Point3D{5, 5, 5}, Point3D{6, 6, 6});
    const Vector3D sum = first + second;
    EXPECT_EQ(sum.getBegin(), (Point3D{1, 1, 1}));
    expectComponents(sum, 2, 3, 4);
}

TEST(Vector3DTest, CompoundAdditionAndSubtraction) {
    Vector3D vector(1, 2, 3);
    vector += Vector3D(1, 1, 1);
    expectComponents(vector, 2, 3, 4);
    vector -= Vector3D(2, 2, 2);
    expectComponents(vector, 0, 1, 2);
}

TEST(Vector3DTest, Subtraction) {
    const Vector3D difference = Vector3D(5, 5, 5) - Vector3D(1, 2, 3);
    expectComponents(difference, 4, 3, 2);
}

TEST(Vector3DTest, CrossProductOfBasisVectors) {
    const Vector3D axisX(1, 0, 0);
    const Vector3D axisY(0, 1, 0);
    expectComponents(axisX * axisY, 0, 0, 1);
    expectComponents(axisY * axisX, 0, 0, -1);
}

TEST(Vector3DTest, CompoundCrossProduct) {
    Vector3D vector(2, 3, 4);
    vector *= Vector3D(5, 6, 7);
    expectComponents(vector, -3, 6, -3);
}

TEST(Vector3DTest, MultiplicationByNumberBothSides) {
    const Vector3D vector(1, -2, 3);
    expectComponents(vector * 2.0, 2, -4, 6);
    expectComponents(2.0 * vector, 2, -4, 6);
    Vector3D compound(vector);
    compound *= -1.0;
    expectComponents(compound, -1, 2, -3);
}

TEST(Vector3DTest, DivisionByNumber) {
    expectComponents(Vector3D(2, 4, 6) / 2.0, 1, 2, 3);
    Vector3D compound(3, 6, 9);
    compound /= 3.0;
    expectComponents(compound, 1, 2, 3);
}

TEST(Vector3DTest, DivisionByZeroThrows) {
    Vector3D vector(1, 2, 3);
    EXPECT_THROW(vector /= 0.0, std::invalid_argument);
    EXPECT_THROW(static_cast<void>(vector / 0.0), std::invalid_argument);
    EXPECT_EQ(vector, Vector3D(1, 2, 3));
}

TEST(Vector3DTest, CosineOfAngle) {
    EXPECT_NEAR(Vector3D(1, 0, 0).cosineWith(Vector3D(0, 5, 0)), 0.0, kTolerance);
    EXPECT_NEAR(Vector3D(1, 0, 0).cosineWith(Vector3D(3, 0, 0)), 1.0, kTolerance);
    EXPECT_NEAR(Vector3D(1, 0, 0).cosineWith(Vector3D(-2, 0, 0)), -1.0, kTolerance);
    EXPECT_NEAR(Vector3D(1, 1, 0).cosineWith(Vector3D(1, 0, 0)), std::sqrt(2.0) / 2, kTolerance);
}

TEST(Vector3DTest, CosineWithZeroVectorThrows) {
    EXPECT_THROW(static_cast<void>(Vector3D().cosineWith(Vector3D(1, 0, 0))), std::domain_error);
    EXPECT_THROW(static_cast<void>(Vector3D(1, 0, 0).cosineWith(Vector3D())), std::domain_error);
}

TEST(Vector3DTest, OrderingComparesLengths) {
    const Vector3D shortVector(1, 0, 0);
    const Vector3D longVector(0, 0, 2);
    EXPECT_TRUE(shortVector < longVector);
    EXPECT_TRUE(shortVector <= longVector);
    EXPECT_TRUE(longVector > shortVector);
    EXPECT_TRUE(longVector >= shortVector);
    EXPECT_FALSE(longVector < shortVector);
    EXPECT_FALSE(shortVector > longVector);
}

TEST(Vector3DTest, EqualLengthButDifferentDirection) {
    const Vector3D first(1, 0, 0);
    const Vector3D second(0, 1, 0);
    EXPECT_FALSE(first < second);
    EXPECT_FALSE(first > second);
    EXPECT_TRUE(first <= second);
    EXPECT_TRUE(first >= second);
    EXPECT_NE(first, second);
}

TEST(Vector3DTest, EqualityUsesTolerance) {
    const Vector3D first(0.1 + 0.2, 0, 0);
    const Vector3D second(0.3, 0, 0);
    EXPECT_EQ(first, second);
    EXPECT_FALSE(first != second);
}

TEST(Vector3DTest, PointEquality) {
    EXPECT_EQ((Point3D{1, 2, 3}), (Point3D{1, 2, 3}));
    EXPECT_NE((Point3D{1, 2, 3}), (Point3D{1, 2, 4}));
    EXPECT_NE((Point3D{1, 2, 3}), (Point3D{1, 0, 3}));
    EXPECT_NE((Point3D{1, 2, 3}), (Point3D{0, 2, 3}));
}

TEST(Vector3DTest, WritesToStream) {
    std::ostringstream output;
    output << Vector3D(Point3D{1, 2, 3}, Point3D{4, 5, 6});
    EXPECT_EQ(output.str(), "[(1, 2, 3) -> (4, 5, 6)]");
}

TEST(Vector3DTest, ReadsFromStream) {
    std::istringstream input("[(1, 2, 3) -> (4.5, -5, 6)]");
    Vector3D vector;
    ASSERT_TRUE(input >> vector);
    EXPECT_EQ(vector, Vector3D(Point3D{1, 2, 3}, Point3D{4.5, -5, 6}));
}

TEST(Vector3DTest, WriteThenReadGivesSameVector) {
    const Vector3D original(Point3D{-1.5, 0, 2}, Point3D{3, 4, -7.25});
    std::stringstream stream;
    stream << original;
    Vector3D restored;
    ASSERT_TRUE(stream >> restored);
    EXPECT_EQ(restored, original);
}

TEST(Vector3DTest, InvalidInputSetsFailbitAndKeepsValue) {
    const char* invalidInputs[] = {"(1, 2, 3) -> (4, 5, 6)]", "[(1, 2, 3) => (4, 5, 6)]",
                                   "[(1, 2, 3) -> (4, 5, 6)", "[(1; 2, 3) -> (4, 5, 6)]",
                                   "[(1, 2, x) -> (4, 5, 6)]", ""};
    for (const char* text : invalidInputs) {
        std::istringstream input(text);
        Vector3D vector(7, 8, 9);
        EXPECT_FALSE(input >> vector) << text;
        EXPECT_EQ(vector, Vector3D(7, 8, 9)) << text;
    }
}

TEST(Vector3DTest, PointStreamRoundTrip) {
    std::stringstream stream;
    stream << Point3D{1, -2, 3.5};
    Point3D point;
    ASSERT_TRUE(stream >> point);
    EXPECT_EQ(point, (Point3D{1, -2, 3.5}));
}
