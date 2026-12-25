#include "flights.h"

namespace air {

using namespace std;

bool Airport::abroadFrom(const Airport& other) const {
    return country != other.country;
}

void Route::validate() const {
    if (origin.code == destination.code || km <= 0) throw RouteError("Некорректный маршрут");
}

Route Route::reversed() const {
    return {destination, origin, km};
}

bool Route::international() const {
    return origin.abroadFrom(destination);
}

int Aircraft::capacity() const {
    return rows * static_cast<int>(letters.size());
}

vector<string> Aircraft::layout() const {
    vector<string> seats;
    for (int row = 1; row <= rows; ++row) {
        for (char letter : letters) seats.push_back(to_string(row) + letter);
    }
    return seats;
}

SeatMap::SeatMap(const Aircraft& plane) {
    freeSeats = plane.layout();
}

bool SeatMap::available(const string& seat) const {
    return find(freeSeats.begin(), freeSeats.end(), seat) != freeSeats.end();
}

void SeatMap::reserve(const string& seat) {
    // Инкапсуляция: изменить закрытый список можно только через методы SeatMap.
    auto it = find(freeSeats.begin(), freeSeats.end(), seat);
    if (it == freeSeats.end()) throw SeatError("Место недоступно");
    freeSeats.erase(it);
}

int SeatMap::remaining() const {
    return static_cast<int>(freeSeats.size());
}

int Flight::arrival() const {
    return departure + duration;
}

void Flight::delay(int minutes) {
    if (minutes <= 0 || status != "расписание") throw FlightError("Рейс нельзя задержать");
    departure += minutes;
}

void Flight::openBoarding() {
    if (status != "расписание") throw FlightError("Посадка уже объявлена");
    status = "посадка";
}

void Flight::depart() {
    if (status != "посадка") throw FlightError("Сначала откройте посадку");
    status = "вылетел";
}

int Connection::transferTime() const {
    return second.departure - first.arrival();
}

bool Connection::possible() const {
    return first.route.destination.code == second.route.origin.code && transferTime() >= minimumMinutes;
}

void Schedule::add(const Flight& flight) {
    if (flight.route.origin.code != airport.code) throw ScheduleError("Другой аэропорт");
    for (auto item : departures) {
        if (item->number == flight.number) throw ScheduleError("Рейс уже есть");
    }
    departures.push_back(&flight);
}

int Schedule::countTo(const string& city) const {
    int count = 0;
    for (auto flight : departures) {
        if (flight->route.destination.city == city) ++count;
    }
    return count;
}

int Airline::fleetCapacity() const {
    int total = 0;
    for (const auto& plane : fleet) total += plane.capacity();
    return total;
}

bool Airline::operates(const string& model) const {
    for (const auto& plane : fleet) {
        if (plane.model == model) return true;
    }
    return false;
}

void Gate::assign(const Flight& flight) {
    if (assigned) throw ScheduleError("Выход занят");
    assigned = &flight;
}

void Gate::release() {
    if (!assigned || assigned->status != "вылетел") throw FlightError("Выход ещё нельзя освободить");
    assigned = nullptr;
}

int DelayNotice::minutesLate() const {
    return max(0, flight.departure - originalTime);
}

bool DelayNotice::requiresMeal(int threshold) const {
    return minutesLate() >= threshold;
}

} // namespace air
