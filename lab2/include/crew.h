#pragma once

#include "flights.h"

namespace air {

using namespace std;

struct Employee {
    string name;
    int number;
    int hourlyRate;
    int pay(int hours) const;
    bool sameEmployee(const Employee& other) const;
};

struct Qualification {
    string model;
    int issued;
    int expires;
    bool active(int date) const;
    bool permits(const Aircraft& plane, int date) const;
};

struct Pilot : Employee {
    Qualification certificate;
    int loggedHours;
    int captainHours;
    bool canLead(const Aircraft& plane, int day) const;
    void logHours(int hours);
};

struct Attendant : Employee {
    string language;
    int trainingUntil;
    int completedTrips;
    bool canServe(int date) const;
    bool canAssist(const string& requestedLanguage, int day) const;
};

struct Crew {
    const Pilot& captain;
    const Aircraft& plane;
    int day;
    vector<const Attendant*> cabin;
    void enlist(const Attendant& person);
    bool ready(int requiredCabin) const;
};

struct Shift {
    const Employee& employee;
    int startMinute;
    int endMinute;
    int minutes() const;
    bool clashes(const Shift& other) const;
};

struct Roster {
    string department;
    int day;
    vector<Shift> shifts;
    void schedule(const Shift& shift);
    int workedMinutes(const Employee& worker) const;
};

struct Payroll {
    const Employee& worker;
    int regularHours;
    int extraHours;
    int bonus;
    int overtimePay() const;
    int grossPay() const;
};

struct LeaveRequest {
    const Employee& employee;
    int firstDay;
    int lastDay;
    int length() const;
    bool covers(int day) const;
};

} // namespace air
