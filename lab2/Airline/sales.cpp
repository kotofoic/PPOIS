#include "sales.h"

namespace air {

using namespace std;

bool Passport::validOn(int date) const {
    return !number.empty() && date <= validUntil;
}

void Passport::check(int date) const {
    if (!validOn(date)) throw DocumentError("Документ недействителен");
}

int Passenger::ageOn(int date) const {
    return date / 10000 - birthday / 10000 - (date % 10000 < birthday % 10000);
}

bool Passenger::needsEscort(int date) const {
    constexpr int soloAge = 12;
    return ageOn(date) < soloAge;
}

int Fare::excess(int kg) const {
    return max(0, kg - includedKg);
}

int EconomyFare::price(const Route& route) const {
    return basePrice + route.km * ratePerKm;
}

int BusinessFare::price(const Route& route) const {
    return basePrice + route.km * ratePerKm + serviceFee;
}

bool Ticket::belongsTo(const Passenger& passenger) const {
    return owner.passport.number == passenger.passport.number && owner.passport.country == passenger.passport.country;
}

bool Ticket::registrationOpen() const {
    return flight.status != "вылетел";
}

int TicketOffice::quote(const Fare& fare, const Route& route) const {
    // Полиморфизм: вызов один, формулу выбирает фактический тип тарифа.
    return fare.price(route);
}

Ticket TicketOffice::sell(Flight& flight, const Passenger& passenger, const Fare& fare, const string& seat, int cash, int date) {
    flight.route.validate();
    passenger.passport.check(date);
    if (flight.status != "расписание") throw FlightError("Продажа закрыта");
    int price = quote(fare, flight.route);
    if (cash < price) throw PaymentError("Недостаточно денег");
    flight.seats.reserve(seat);
    revenue += price;
    return {name + to_string(nextNumber++), passenger, flight, seat, price};
}

bool Discount::applies(int amount) const {
    return amount >= minimum;
}

int Discount::discounted(int amount) const {
    if (!applies(amount)) return amount;
    return amount - amount * percent / 100;
}

bool GroupOffer::qualifies(int people) const {
    return people >= minPeople;
}

int GroupOffer::total(const Route& route, int people) const {
    if (people < 1) throw BookingError("Группа пуста");
    int cost = people * fare.price(route);
    return qualifies(people) ? discount.discounted(cost) : cost;
}

bool Voucher::covers(int amount, int day) const {
    return day <= expires && amount > 0 && amount <= balance;
}

void Voucher::spend(int amount, int day) {
    if (!covers(amount, day)) throw PaymentError("Сертификат не покрывает сумму");
    balance -= amount;
}

void LoyaltyAccount::credit(const Ticket& ticket) {
    if (!ticket.belongsTo(owner) || ticket.flight.status != "вылетел") throw PointsError("Перелёт не подтверждён");
    if (find(credited.begin(), credited.end(), ticket.id) != credited.end()) throw PointsError("Мили уже начислены");
    credited.push_back(ticket.id);
    miles += ticket.flight.route.km;
}

void LoyaltyAccount::redeem(int amount) {
    if (amount <= 0 || amount > miles) throw PointsError("Недостаточно миль");
    miles -= amount;
}

int Receipt::change() const {
    return cash - ticket.paid;
}

bool Receipt::exactPayment() const {
    return change() == 0;
}

} // namespace air
