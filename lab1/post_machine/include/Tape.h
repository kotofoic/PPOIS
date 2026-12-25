#ifndef PPOIS_LAB1_TAPE_H
#define PPOIS_LAB1_TAPE_H

#include <iosfwd>
#include <set>
#include <string>

namespace post {

using Position = long long;

class Tape {
public:
    static constexpr char kEmptySymbol = '0';
    static constexpr char kMarkedSymbol = '1';
    Tape() = default;
    Tape(Position firstPosition, const std::string& cells);

    [[nodiscard]] bool isMarked(Position position) const;

    void setCell(Position position, bool marked);
    void clear();

    [[nodiscard]] std::size_t markedCount() const;
    [[nodiscard]] bool isEmpty() const;
    [[nodiscard]] Position leftmostMark() const;
    [[nodiscard]] Position rightmostMark() const;
    [[nodiscard]] std::string render(Position from, Position to) const;

    bool operator==(const Tape& other) const;
    bool operator!=(const Tape& other) const;

private:
    // Храним только номера ячеек с метками.
    std::set<Position> markedCells_;
};

std::ostream& operator<<(std::ostream& output, const Tape& tape);
std::istream& operator>>(std::istream& input, Tape& tape);

}

#endif
