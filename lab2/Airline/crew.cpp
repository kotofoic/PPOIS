#include "crew.h"

namespace air {

using namespace std;

int Employee::pay(int hours) const {
    if (hours < 0) throw CrewError("Отрицательные часы");
    return hourlyRate * hours;
}

bool Employee::sameEmployee(const Employee& other) const {
    return number == other.number;
}

bool Qualification::active(int date) const {
    return issued <= date && date <= expires;
}

bool Qualification::permits(const Aircraft& plane, int date) const {
    return model == plane.model && active(date);
}

bool Pilot::canLead(const Aircraft& plane, int day) const {
    return loggedHours >= captainHours && certificate.permits(plane, day);
}

void Pilot::logHours(int hours) {
    if (hours <= 0) throw CrewError("Налёт должен быть положительным");
    loggedHours += hours;
}

bool Attendant::canServe(int date) const {
    return date <= trainingUntil;
}

bool Attendant::canAssist(const string& requestedLanguage, int day) const {
    return canServe(day) && language == requestedLanguage;
}

void Crew::enlist(const Attendant& person) {
    if (!person.canServe(day)) throw CrewError("Обучение просрочено");
    for (auto member : cabin) {
        if (member->sameEmployee(person)) throw CrewError("Сотрудник уже назначен");
    }
    cabin.push_back(&person);
}

bool Crew::ready(int requiredCabin) const {
    return captain.canLead(plane, day) && static_cast<int>(cabin.size()) >= requiredCabin;
}

int Shift::minutes() const {
    return endMinute - startMinute;
}

bool Shift::clashes(const Shift& other) const {
    return employee.sameEmployee(other.employee) && startMinute < other.endMinute && other.startMinute < endMinute;
}

void Roster::schedule(const Shift& shift) {
    if (shift.minutes() <= 0) throw ScheduleError("Пустая смена");
    for (const auto& other : shifts) {
        if (other.clashes(shift)) throw ScheduleError("Смены пересекаются");
    }
    shifts.push_back(shift);
}

int Roster::workedMinutes(const Employee& worker) const {
    int total = 0;
    for (const auto& shift : shifts) {
        if (worker.sameEmployee(shift.employee)) total += shift.minutes();
    }
    return total;
}

int Payroll::overtimePay() const {
    return worker.pay(extraHours) * 2;
}

int Payroll::grossPay() const {
    return worker.pay(regularHours) + overtimePay() + bonus;
}

int LeaveRequest::length() const {
    return lastDay - firstDay + 1;
}

bool LeaveRequest::covers(int day) const {
    return firstDay <= day && day <= lastDay;
}

} // namespace air
