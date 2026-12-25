#ifndef PPOIS_LAB1_VECTOR3D_H
#define PPOIS_LAB1_VECTOR3D_H

#include <iosfwd>

namespace geometry {

struct Point3D {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    bool operator==(const Point3D& other) const;
    bool operator!=(const Point3D& other) const;
};

/// Вектор задан двумя точками. Операции меняют конец, сохраняя начало.
class Vector3D {
public:
    static constexpr double kEpsilon = 1e-9;

    Vector3D() = default;
    Vector3D(const Point3D& begin, const Point3D& end);
    Vector3D(double x, double y, double z);
    Vector3D(const Vector3D& other) = default;
    Vector3D& operator=(const Vector3D& other) = default;
    Vector3D(Vector3D&& other) noexcept = default;
    Vector3D& operator=(Vector3D&& other) noexcept = default;
    ~Vector3D() = default;

    [[nodiscard]] const Point3D& getBegin() const;
    [[nodiscard]] const Point3D& getEnd() const;
    [[nodiscard]] Point3D getComponents() const;
    [[nodiscard]] double length() const;
    [[nodiscard]] double cosineWith(const Vector3D& other) const;

    Vector3D& operator+=(const Vector3D& other);
    Vector3D& operator-=(const Vector3D& other);
    Vector3D& operator*=(const Vector3D& other);
    Vector3D& operator*=(double factor);
    Vector3D& operator/=(double divisor);

    bool operator==(const Vector3D& other) const;
    bool operator!=(const Vector3D& other) const;
    bool operator<(const Vector3D& other) const;
    bool operator<=(const Vector3D& other) const;
    bool operator>(const Vector3D& other) const;
    bool operator>=(const Vector3D& other) const;

private:
    void setComponents(const Point3D& components);

    Point3D begin_;
    Point3D end_;
};

Vector3D operator+(Vector3D left, const Vector3D& right);
Vector3D operator-(Vector3D left, const Vector3D& right);
Vector3D operator*(Vector3D left, const Vector3D& right);
Vector3D operator*(Vector3D vector, double factor);
Vector3D operator*(double factor, Vector3D vector);
Vector3D operator/(Vector3D vector, double divisor);

std::ostream& operator<<(std::ostream& output, const Point3D& point);
std::istream& operator>>(std::istream& input, Point3D& point);

std::ostream& operator<<(std::ostream& output, const Vector3D& vector);
std::istream& operator>>(std::istream& input, Vector3D& vector);

}

#endif
