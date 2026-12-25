#include "Vector3D.h"

#include <cmath>
#include <istream>
#include <ostream>
#include <stdexcept>

namespace geometry {

namespace {

bool nearlyEqual(double first, double second) {
    return std::fabs(first - second) < Vector3D::kEpsilon;
}

void expectSymbol(std::istream& input, char expected) {
    char actual = '\0';
    if (input >> actual && actual != expected) {
        input.setstate(std::ios::failbit);
    }
}

Point3D addPoints(const Point3D& first, const Point3D& second) {
    return {first.x + second.x, first.y + second.y, first.z + second.z};
}

Point3D subtractPoints(const Point3D& first, const Point3D& second) {
    return {first.x - second.x, first.y - second.y, first.z - second.z};
}

Point3D scalePoint(const Point3D& point, double factor) {
    return {point.x * factor, point.y * factor, point.z * factor};
}

}

bool Point3D::operator==(const Point3D& other) const {
    return nearlyEqual(x, other.x) && nearlyEqual(y, other.y) && nearlyEqual(z, other.z);
}

bool Point3D::operator!=(const Point3D& other) const {
    return !(*this == other);
}

Vector3D::Vector3D(const Point3D& begin, const Point3D& end) : begin_(begin), end_(end) {}

Vector3D::Vector3D(double x, double y, double z) : end_{x, y, z} {}

const Point3D& Vector3D::getBegin() const {
    return begin_;
}

const Point3D& Vector3D::getEnd() const {
    return end_;
}

Point3D Vector3D::getComponents() const {
    return subtractPoints(end_, begin_);
}

double Vector3D::length() const {
    const Point3D components = getComponents();
    return std::sqrt(components.x * components.x + components.y * components.y +
                     components.z * components.z);
}

double Vector3D::cosineWith(const Vector3D& other) const {
    const double lengthProduct = length() * other.length();
    if (lengthProduct < kEpsilon) {
        throw std::domain_error("Угол с нулевым вектором не определён");
    }
    const Point3D first = getComponents();
    const Point3D second = other.getComponents();
    const double dotProduct = first.x * second.x + first.y * second.y + first.z * second.z;
    return dotProduct / lengthProduct;
}

void Vector3D::setComponents(const Point3D& components) {
    end_ = addPoints(begin_, components);
}

Vector3D& Vector3D::operator+=(const Vector3D& other) {
    setComponents(addPoints(getComponents(), other.getComponents()));
    return *this;
}

Vector3D& Vector3D::operator-=(const Vector3D& other) {
    setComponents(subtractPoints(getComponents(), other.getComponents()));
    return *this;
}

Vector3D& Vector3D::operator*=(const Vector3D& other) {
    const Point3D first = getComponents();
    const Point3D second = other.getComponents();
    const Point3D crossProduct{first.y * second.z - first.z * second.y,
                               first.z * second.x - first.x * second.z,
                               first.x * second.y - first.y * second.x};
    setComponents(crossProduct);
    return *this;
}

Vector3D& Vector3D::operator*=(double factor) {
    setComponents(scalePoint(getComponents(), factor));
    return *this;
}

Vector3D& Vector3D::operator/=(double divisor) {
    if (std::fabs(divisor) < kEpsilon) {
        throw std::invalid_argument("Деление вектора на ноль");
    }
    return *this *= (1.0 / divisor);
}

bool Vector3D::operator==(const Vector3D& other) const {
    return begin_ == other.begin_ && end_ == other.end_;
}

bool Vector3D::operator!=(const Vector3D& other) const {
    return !(*this == other);
}

bool Vector3D::operator<(const Vector3D& other) const {
    return length() < other.length() - kEpsilon;
}

bool Vector3D::operator<=(const Vector3D& other) const {
    return !(other < *this);
}

bool Vector3D::operator>(const Vector3D& other) const {
    return other < *this;
}

bool Vector3D::operator>=(const Vector3D& other) const {
    return !(*this < other);
}

Vector3D operator+(Vector3D left, const Vector3D& right) {
    return left += right;
}

Vector3D operator-(Vector3D left, const Vector3D& right) {
    return left -= right;
}

Vector3D operator*(Vector3D left, const Vector3D& right) {
    return left *= right;
}

Vector3D operator*(Vector3D vector, double factor) {
    return vector *= factor;
}

Vector3D operator*(double factor, Vector3D vector) {
    return vector *= factor;
}

Vector3D operator/(Vector3D vector, double divisor) {
    return vector /= divisor;
}

std::ostream& operator<<(std::ostream& output, const Point3D& point) {
    return output << '(' << point.x << ", " << point.y << ", " << point.z << ')';
}

std::istream& operator>>(std::istream& input, Point3D& point) {
    Point3D parsed;
    expectSymbol(input, '(');
    input >> parsed.x;
    expectSymbol(input, ',');
    input >> parsed.y;
    expectSymbol(input, ',');
    input >> parsed.z;
    expectSymbol(input, ')');
    if (input) {
        point = parsed;
    }
    return input;
}

std::ostream& operator<<(std::ostream& output, const Vector3D& vector) {
    return output << '[' << vector.getBegin() << " -> " << vector.getEnd() << ']';
}

std::istream& operator>>(std::istream& input, Vector3D& vector) {
    Point3D begin;
    Point3D end;
    expectSymbol(input, '[');
    input >> begin;
    expectSymbol(input, '-');
    expectSymbol(input, '>');
    input >> end;
    expectSymbol(input, ']');
    if (input) {
        vector = Vector3D(begin, end);
    }
    return input;
}

}
