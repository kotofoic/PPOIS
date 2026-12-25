#pragma once

#include "terminal.h"

namespace air {

using namespace std;

struct Meal {
    string name;
    int cost;
    bool vegetarian;
    int priceFor(int portions) const;
    bool suitable(bool wantsVegetarian) const;
};

struct MealStock {
    Meal meal;
    int portions;
    int reorderLevel;
    void serve(int count);
    int shortage(int expected) const;
    bool needsOrder() const;
};

struct MealOrder {
    const Ticket& ticket;
    bool vegetarian;
    int portions;
    int charge(MealStock& stock) const;
    bool forFlight(const Flight& flight) const;
};

struct Cargo {
    string label;
    int packages;
    int kgEach;
    int weight() const;
    int freightCost(int ratePerKg) const;
};

struct CargoHold {
    const Flight& flight;
    int limitKg;
    vector<Cargo> cargo;
    int spareKg() const;
    void load(const Cargo& item);
};

struct Inspection {
    const Aircraft& plane;
    int lastHours;
    int intervalHours;
    int dueAt() const;
    bool due(int loggedHours) const;
};

struct MaintenanceLog {
    const Aircraft& plane;
    string station;
    vector<int> readings;
    void record(const Inspection& inspection, int hours);
    int sinceLast(int hours) const;
};

struct CleaningTask {
    const Aircraft& plane;
    int minutesPerRow;
    int teamSize;
    int workMinutes() const;
    int elapsedMinutes() const;
};

struct Feedback {
    const Ticket& ticket;
    int score;
    string comment;
    bool valid() const;
    bool needsReply() const;
};

struct Survey {
    const Flight& flight;
    string topic;
    vector<Feedback> answers;
    void submit(const Feedback& feedback);
    double average() const;
};

} // namespace air
