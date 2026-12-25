#pragma once

#include "flights.h"

namespace air {

using namespace std;

struct Passport {
    string number;
    string country;
    int validUntil;
    bool validOn(int date) const;
    void check(int date) const;
};

struct Passenger {
    string name;
    int birthday;
    Passport passport;
    int ageOn(int date) const;
    bool needsEscort(int date) const;
};

struct Fare {
    int basePrice = 100;
    int includedKg = 15;
    // Абстракция: любой тариф умеет вычислять цену билета.
    virtual int price(const Route& route) const = 0;
    virtual ~Fare() = default;
    int excess(int kg) const;
};

struct EconomyFare : Fare {
    int ratePerKm = 1;
    // Наследование: эконом использует базовую цену и норму багажа из Fare.
    int price(const Route& route) const override;
};

struct BusinessFare : Fare {
    int ratePerKm = 2;
    int serviceFee = 80;
    int price(const Route& route) const override;
};

struct Ticket {
    string id;
    const Passenger& owner;
    Flight& flight;
    string seat;
    int paid;
    bool belongsTo(const Passenger& passenger) const;
    bool registrationOpen() const;
};

struct TicketOffice {
    string name;
    int nextNumber = 1;
    int revenue = 0;
    int quote(const Fare& fare, const Route& route) const;
    Ticket sell(Flight& flight, const Passenger& passenger, const Fare& fare, const string& seat, int cash, int date);
};

struct Discount {
    string name;
    int percent;
    int minimum;
    bool applies(int amount) const;
    int discounted(int amount) const;
};

struct GroupOffer {
    const Fare& fare;
    int minPeople;
    Discount discount;
    bool qualifies(int people) const;
    int total(const Route& route, int people) const;
};

struct Voucher {
    string code;
    int balance;
    int expires;
    bool covers(int amount, int day) const;
    void spend(int amount, int day);
};

struct LoyaltyAccount {
    const Passenger& owner;
    int miles;
    vector<string> credited;
    void credit(const Ticket& ticket);
    void redeem(int amount);
};

struct Receipt {
    const Ticket& ticket;
    int cash;
    string cashier;
    int change() const;
    bool exactPayment() const;
};

} // namespace air
