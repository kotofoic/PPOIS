#pragma once

#include "sales.h"

namespace air {

using namespace std;

struct Bag {
    string tag;
    int kg;
    const Passenger& owner;
    void validate() const;
    int extraFee(const Fare& fare, int perKg) const;
};

struct BagDrop {
    const Flight& flight;
    int maxKg;
    vector<Bag> bags;
    void accept(const Ticket& ticket, const Bag& bag);
    int totalWeight() const;
};

struct BoardingPass {
    const Ticket& ticket;
    string gate;
    int group;
    bool atGate(const Gate& exit) const;
    bool groupCalled(int currentGroup) const;
};

struct CheckInDesk {
    const Flight& flight;
    string gate;
    vector<string> registered;
    bool has(const Ticket& ticket) const;
    BoardingPass checkIn(const Ticket& ticket, int group);
};

struct BoardingList {
    const Gate& gate;
    int currentGroup;
    vector<string> boarded;
    void admit(const BoardingPass& pass);
    int missing(const CheckInDesk& desk) const;
};

struct BagClaim {
    int belt;
    const Flight& flight;
    vector<string> returned;
    bool delivered(const Bag& bag) const;
    void handOver(const Bag& bag, const Ticket& ticket, const BagDrop& drop);
};

struct LostItem {
    string description;
    string location;
    const Passenger& applicant;
    bool closed = false;
    bool matches(const string& item, const string& place) const;
    void resolve(const string& item, const string& place);
};

struct WaitingList {
    const Flight& flight;
    int limit;
    vector<string> names;
    void join(const Passenger& passenger);
    string invite();
};

struct Lounge {
    string name;
    int capacity;
    int visitors = 0;
    void enter(int people);
    void leave(int people);
};

struct TransferBus {
    string number;
    int capacity;
    int tripMinutes;
    int tripsFor(int people) const;
    int timeFor(int people) const;
};

} // namespace air
