#include "terminal.h"

namespace air {

using namespace std;

void Bag::validate() const {
    if (tag.empty() || kg <= 0) throw BaggageError("Проверьте бирку и массу");
}

int Bag::extraFee(const Fare& fare, int perKg) const {
    validate();
    return fare.excess(kg) * perKg;
}

void BagDrop::accept(const Ticket& ticket, const Bag& bag) {
    bag.validate();
    if (&ticket.flight != &flight || !ticket.registrationOpen() || !ticket.belongsTo(bag.owner)) throw BaggageError("Багаж не подходит к билету");
    if (bag.kg > maxKg) throw BaggageError("Слишком тяжёлый чемодан");
    for (const auto& item : bags) {
        if (item.tag == bag.tag) throw BaggageError("Бирка уже есть");
    }
    bags.push_back(bag);
}

int BagDrop::totalWeight() const {
    int total = 0;
    for (const auto& bag : bags) total += bag.kg;
    return total;
}

bool BoardingPass::atGate(const Gate& exit) const {
    return exit.assigned == &ticket.flight && gate == exit.terminal + to_string(exit.number);
}

bool BoardingPass::groupCalled(int currentGroup) const {
    return group <= currentGroup;
}

bool CheckInDesk::has(const Ticket& ticket) const {
    return find(registered.begin(), registered.end(), ticket.id) != registered.end();
}

BoardingPass CheckInDesk::checkIn(const Ticket& ticket, int group) {
    if (&ticket.flight != &flight || !ticket.registrationOpen() || has(ticket) || group < 1) throw BoardingError("Регистрация невозможна");
    registered.push_back(ticket.id);
    return {ticket, gate, group};
}

void BoardingList::admit(const BoardingPass& pass) {
    if (!pass.atGate(gate) || !pass.groupCalled(currentGroup) || pass.ticket.flight.status != "посадка") throw BoardingError("Посадка недоступна");
    if (find(boarded.begin(), boarded.end(), pass.ticket.id) != boarded.end()) throw BoardingError("Талон уже использован");
    boarded.push_back(pass.ticket.id);
}

int BoardingList::missing(const CheckInDesk& desk) const {
    int count = 0;
    for (const auto& id : desk.registered) {
        if (find(boarded.begin(), boarded.end(), id) == boarded.end()) ++count;
    }
    return count;
}

bool BagClaim::delivered(const Bag& bag) const {
    return find(returned.begin(), returned.end(), bag.tag) != returned.end();
}

void BagClaim::handOver(const Bag& bag, const Ticket& ticket, const BagDrop& drop) {
    if (&flight != &ticket.flight || &drop.flight != &flight || !ticket.belongsTo(bag.owner) || delivered(bag)) throw BaggageError("Выдача невозможна");
    for (const auto& item : drop.bags) {
        if (item.tag == bag.tag && ticket.belongsTo(item.owner)) {
            returned.push_back(item.tag);
            return;
        }
    }
    throw BaggageError("Бирка не найдена");
}

bool LostItem::matches(const string& item, const string& place) const {
    return !closed && description == item && location == place;
}

void LostItem::resolve(const string& item, const string& place) {
    if (!matches(item, place)) throw BaggageError("Вещь не совпала");
    closed = true;
}

void WaitingList::join(const Passenger& passenger) {
    if (static_cast<int>(names.size()) >= limit) throw BookingError("Очередь заполнена");
    if (find(names.begin(), names.end(), passenger.passport.number) != names.end()) throw BookingError("Пассажир уже в очереди");
    names.push_back(passenger.passport.number);
}

string WaitingList::invite() {
    if (names.empty() || !flight.seats.remaining() || flight.status != "расписание") throw BookingError("Приглашение невозможно");
    string first = names.front();
    names.erase(names.begin());
    return first;
}

void Lounge::enter(int people) {
    if (people < 1 || visitors + people > capacity) throw BookingError("Недостаточно мест в зале");
    visitors += people;
}

void Lounge::leave(int people) {
    if (people < 1 || people > visitors) throw BookingError("Проверьте размер группы");
    visitors -= people;
}

int TransferBus::tripsFor(int people) const {
    if (capacity <= 0 || people < 0) throw ScheduleError("Проверьте вместимость");
    return (people + capacity - 1) / capacity;
}

int TransferBus::timeFor(int people) const {
    return tripsFor(people) * tripMinutes;
}

} // namespace air
