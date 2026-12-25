#ifndef PPOIS_LAB1_CARRIAGE_H
#define PPOIS_LAB1_CARRIAGE_H

#include <iosfwd>

#include "Tape.h"

namespace post {

class Carriage {
public:
    explicit Carriage(Position position = 0);
    [[nodiscard]] Position getPosition() const;
    void setPosition(Position position);

    Carriage& operator++();
    Carriage operator++(int);
    Carriage& operator--();
    Carriage operator--(int);

    bool operator==(const Carriage& other) const;
    bool operator!=(const Carriage& other) const;

private:
    Position position_;
};

std::ostream& operator<<(std::ostream& output, const Carriage& carriage);
std::istream& operator>>(std::istream& input, Carriage& carriage);

}

#endif
