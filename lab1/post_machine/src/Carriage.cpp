#include "Carriage.h"

#include <istream>
#include <ostream>

namespace post {

Carriage::Carriage(Position position) : position_(position) {}

Position Carriage::getPosition() const {
    return position_;
}

void Carriage::setPosition(Position position) {
    position_ = position;
}

Carriage& Carriage::operator++() {
    ++position_;
    return *this;
}

Carriage Carriage::operator++(int) {
    const Carriage previous = *this;
    ++position_;
    return previous;
}

Carriage& Carriage::operator--() {
    --position_;
    return *this;
}

Carriage Carriage::operator--(int) {
    const Carriage previous = *this;
    --position_;
    return previous;
}

bool Carriage::operator==(const Carriage& other) const {
    return position_ == other.position_;
}

bool Carriage::operator!=(const Carriage& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& output, const Carriage& carriage) {
    return output << carriage.getPosition();
}

std::istream& operator>>(std::istream& input, Carriage& carriage) {
    Position position = 0;
    if (input >> position) {
        carriage.setPosition(position);
    }
    return input;
}

}
