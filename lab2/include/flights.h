#pragma once

#include "errors.h"

namespace air {

using namespace std;

struct Airport {
    string code;
    string city;
    string country;
    bool abroadFrom(const Airport& other) const;
};

struct Route {
    Airport origin;
    Airport destination;
    int km;
    void validate() const;
    Route reversed() const;
    bool international() const;
};

struct Aircraft {
    string tail;
    string model;
    int rows;
    string letters;
    int capacity() const;
    vector<string> layout() const;
};

struct SeatMap {
private:
    vector<string> freeSeats;
public:
    explicit SeatMap(const Aircraft& plane);
    bool available(const string& seat) const;
    void reserve(const string& seat);
    int remaining() const;
};

struct Flight {
    string number;
    Route route;
    int departure;
    int duration;
    SeatMap seats;
    string status = "расписание";
    int arrival() const;
    void delay(int minutes);
    void openBoarding();
    void depart();
};

struct Connection {
    const Flight& first;
    const Flight& second;
    int minimumMinutes;
    int transferTime() const;
    bool possible() const;
};

struct Schedule {
    Airport airport;
    string day;
    vector<const Flight*> departures;
    void add(const Flight& flight);
    int countTo(const string& city) const;
};

struct Airline {
    string name;
    string code;
    vector<Aircraft> fleet;
    int fleetCapacity() const;
    bool operates(const string& model) const;
};

struct Gate {
    string terminal;
    int number;
    const Flight* assigned = nullptr;
    void assign(const Flight& flight);
    void release();
};

struct DelayNotice {
    const Flight& flight;
    int originalTime;
    string reason;
    int minutesLate() const;
    bool requiresMeal(int threshold) const;
};

} // namespace air
