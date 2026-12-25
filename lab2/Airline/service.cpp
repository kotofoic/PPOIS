#include "service.h"

namespace air {

using namespace std;

int Meal::priceFor(int portions) const {
    if (portions < 0) throw StockError("Отрицательное число порций");
    return portions * cost;
}

bool Meal::suitable(bool wantsVegetarian) const {
    return !wantsVegetarian || vegetarian;
}

void MealStock::serve(int count) {
    if (count <= 0 || count > portions) throw StockError("Недостаточно порций");
    portions -= count;
}

int MealStock::shortage(int expected) const {
    return max(0, expected - portions);
}

bool MealStock::needsOrder() const {
    return portions <= reorderLevel;
}

int MealOrder::charge(MealStock& stock) const {
    if (!stock.meal.suitable(vegetarian)) throw StockError("Меню не подходит");
    int total = stock.meal.priceFor(portions);
    stock.serve(portions);
    return total;
}

bool MealOrder::forFlight(const Flight& flight) const {
    return &ticket.flight == &flight;
}

int Cargo::weight() const {
    return packages * kgEach;
}

int Cargo::freightCost(int ratePerKg) const {
    return weight() * ratePerKg;
}

int CargoHold::spareKg() const {
    int free = limitKg;
    for (const auto& item : cargo) free -= item.weight();
    return free;
}

void CargoHold::load(const Cargo& item) {
    if (item.packages <= 0 || item.kgEach <= 0 || item.weight() > spareKg()) throw StockError("Груз не помещается");
    cargo.push_back(item);
}

int Inspection::dueAt() const {
    return lastHours + intervalHours;
}

bool Inspection::due(int loggedHours) const {
    return loggedHours >= dueAt();
}

void MaintenanceLog::record(const Inspection& inspection, int hours) {
    if (inspection.plane.tail != plane.tail || hours < inspection.lastHours) throw ScheduleError("Проверьте борт и налёт");
    if (!readings.empty() && hours <= readings.back()) throw ScheduleError("Запись не новее предыдущей");
    readings.push_back(hours);
}

int MaintenanceLog::sinceLast(int hours) const {
    if (readings.empty() || hours < readings.back()) throw ScheduleError("Проверьте журнал");
    return hours - readings.back();
}

int CleaningTask::workMinutes() const {
    return plane.rows * minutesPerRow;
}

int CleaningTask::elapsedMinutes() const {
    if (teamSize < 1) throw CrewError("Бригада пуста");
    return (workMinutes() + teamSize - 1) / teamSize;
}

bool Feedback::valid() const {
    return score >= 1 && score <= 5;
}

bool Feedback::needsReply() const {
    return valid() && score <= 3;
}

void Survey::submit(const Feedback& feedback) {
    if (!feedback.valid() || &feedback.ticket.flight != &flight) throw BookingError("Проверьте отзыв");
    for (const auto& item : answers) {
        if (item.ticket.id == feedback.ticket.id) throw BookingError("Отзыв уже принят");
    }
    answers.push_back(feedback);
}

double Survey::average() const {
    if (answers.empty()) return 0.0;
    int total = 0;
    for (const auto& feedback : answers) total += feedback.score;
    return static_cast<double>(total) / answers.size();
}

} // namespace air
