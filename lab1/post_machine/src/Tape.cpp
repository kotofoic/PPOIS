#include "Tape.h"

#include <algorithm>
#include <istream>
#include <ostream>
#include <stdexcept>

#include "PostMachineError.h"

namespace post {

namespace {

bool isTapeSymbol(char symbol) {
    return symbol == Tape::kEmptySymbol || symbol == Tape::kMarkedSymbol;
}

bool isValidCells(const std::string& cells) {
    return std::all_of(cells.begin(), cells.end(), isTapeSymbol);
}

}

Tape::Tape(Position firstPosition, const std::string& cells) {
    if (!isValidCells(cells)) {
        throw PostMachineError("Лента может содержать только символы 0 и 1: " + cells);
    }
    Position position = firstPosition;
    for (const char symbol : cells) {
        setCell(position, symbol == kMarkedSymbol);
        ++position;
    }
}

bool Tape::isMarked(Position position) const {
    return markedCells_.count(position) != 0;
}

void Tape::setCell(Position position, bool marked) {
    if (marked) {
        markedCells_.insert(position);
    } else {
        markedCells_.erase(position);
    }
}

void Tape::clear() {
    markedCells_.clear();
}

std::size_t Tape::markedCount() const {
    return markedCells_.size();
}

bool Tape::isEmpty() const {
    return markedCells_.empty();
}

Position Tape::leftmostMark() const {
    return isEmpty() ? 0 : *markedCells_.begin();
}

Position Tape::rightmostMark() const {
    return isEmpty() ? 0 : *markedCells_.rbegin();
}

std::string Tape::render(Position from, Position to) const {
    if (from > to) {
        throw std::invalid_argument("Начало диапазона ленты больше конца");
    }
    std::string result;
    for (Position position = from; position <= to; ++position) {
        result += isMarked(position) ? kMarkedSymbol : kEmptySymbol;
    }
    return result;
}

bool Tape::operator==(const Tape& other) const {
    return markedCells_ == other.markedCells_;
}

bool Tape::operator!=(const Tape& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& output, const Tape& tape) {
    const Position first = tape.leftmostMark();
    return output << first << ' ' << tape.render(first, tape.rightmostMark());
}

std::istream& operator>>(std::istream& input, Tape& tape) {
    Position firstPosition = 0;
    std::string cells;
    if (!(input >> firstPosition >> cells)) {
        return input;
    }
    if (!isValidCells(cells)) {
        input.setstate(std::ios::failbit);
        return input;
    }
    tape = Tape(firstPosition, cells);
    return input;
}

}
