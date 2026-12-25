#include "crew.h"
#include "planning.h"
#include "service.h"
#include <iostream>

using namespace air;
using namespace std;

#define CHECK(condition) do { if (!(condition)) throw logic_error(#condition); } while (false)

template<class Error, class Action>
void expectError(Action action) {
    try {
        action();
    } catch (const Error&) {
        return;
    }
    throw logic_error("Expected exception");
}

struct Example {
    Airport minsk{"MSQ", "Минск", "BY"};
    Airport petersburg{"LED", "Санкт-Петербург", "RU"};
    Route route{minsk, petersburg, 700};
    Aircraft plane{"EW-1", "E175", 2, "AB"};
    Flight flight{"AV1", route, 600, 90, SeatMap(plane)};
    Passenger anna{"Анна", 20040512, {"P1", "BY", 20300512}};
    EconomyFare economy;
    TicketOffice office{"K"};
    int day = 20261205;

    Ticket buy() { return office.sell(flight, anna, economy, "1A", 900, day); }
};

void testSchedule() {
    Example e;
    Route invalid{e.minsk, e.minsk, 1};
    expectError<RouteError>([&] { invalid.validate(); });
    CHECK(e.route.international());
    Flight back{"AV2", e.route.reversed(), 750, 100, SeatMap(e.plane)};
    Connection transfer{e.flight, back, 60};
    CHECK(transfer.transferTime() == 60 && transfer.possible());
    Itinerary trip{"Минск и обратно", 60, {}};
    CHECK(trip.travelMinutes() == 0 && !trip.visits(e.minsk));
    trip.append(e.flight);
    trip.append(back);
    CHECK(trip.totalFare(e.economy) == 1600 && trip.travelMinutes() == 250);
    CHECK(trip.timeOnGround() == 60 && trip.visits(e.petersburg));
    expectError<ScheduleError>([&] { trip.append(back); });
    e.flight.delay(10);
    CHECK(!transfer.possible());
    DelayNotice notice{e.flight, 600, "погода"};
    CHECK(notice.minutesLate() == 10 && notice.requiresMeal(10));
    Schedule schedule{e.minsk, "суббота", {}};
    schedule.add(e.flight);
    CHECK(schedule.countTo("Санкт-Петербург") == 1);
    expectError<ScheduleError>([&] { schedule.add(e.flight); });
    expectError<ScheduleError>([&] { schedule.add(back); });
    Airline airline{"Авиакомпания", "AV", {e.plane}};
    CHECK(airline.fleetCapacity() == 4 && airline.operates("E175") && !airline.operates("A320"));
    Gate gate{"A", 1};
    gate.assign(e.flight);
    expectError<ScheduleError>([&] { gate.assign(back); });
    expectError<FlightError>([&] { gate.release(); });
    expectError<FlightError>([&] { e.flight.depart(); });
    e.flight.openBoarding();
    expectError<FlightError>([&] { e.flight.openBoarding(); });
    expectError<FlightError>([&] { e.flight.delay(1); });
    e.flight.depart();
    gate.release();
    CHECK(!gate.assigned);
}

void testSales() {
    Example e;
    BusinessFare business;
    CHECK(e.office.quote(business, e.route) == 1580 && e.office.quote(e.economy, e.route) == 800);
    CHECK(e.anna.ageOn(20160511) == 11 && e.anna.needsEscort(20160511));
    CHECK(!e.anna.needsEscort(20160512));
    expectError<DocumentError>([&] { e.anna.passport.check(20300513); });
    expectError<PaymentError>([&] { e.office.sell(e.flight, e.anna, e.economy, "1A", 799, e.day); });
    CHECK(e.flight.seats.available("1A") && e.office.revenue == 0);
    Ticket ticket = e.buy();
    expectError<SeatError>([&] { e.buy(); });
    CHECK(e.office.revenue == 800 && e.flight.seats.remaining() == 3);
    Receipt receipt{ticket, 900, "Касса"};
    CHECK(receipt.change() == 100 && !receipt.exactPayment());
    GroupOffer offer{e.economy, 3, {"Группа", 10, 1000}};
    CHECK(offer.total(e.route, 3) == 2160 && offer.total(e.route, 2) == 1600);
    CHECK(offer.discount.discounted(500) == 500);
    expectError<BookingError>([&] { offer.total(e.route, 0); });
    Voucher voucher{"ABC", 500, e.day};
    voucher.spend(200, e.day);
    CHECK(voucher.balance == 300 && !voucher.covers(1, e.day + 1));
    expectError<PaymentError>([&] { voucher.spend(301, e.day); });
    LoyaltyAccount miles{e.anna, 0, {}};
    expectError<PointsError>([&] { miles.credit(ticket); });
    e.flight.openBoarding();
    expectError<FlightError>([&] { e.buy(); });
    e.flight.depart();
    miles.credit(ticket);
    expectError<PointsError>([&] { miles.credit(ticket); });
    miles.redeem(100);
    CHECK(miles.miles == 600);
    expectError<PointsError>([&] { miles.redeem(601); });
}

void testTerminal() {
    Example e;
    Ticket ticket = e.buy();
    Gate gate{"A", 1};
    gate.assign(e.flight);
    BagDrop drop{e.flight, 32, {}};
    Bag bag{"T1", 19, e.anna};
    CHECK(bag.extraFee(e.economy, 5) == 20);
    drop.accept(ticket, bag);
    CHECK(drop.totalWeight() == 19);
    expectError<BaggageError>([&] { drop.accept(ticket, bag); });
    expectError<BaggageError>([&] { drop.accept(ticket, {"T2", 33, e.anna}); });
    expectError<BaggageError>([&] { drop.accept(ticket, {"", 0, e.anna}); });
    CheckInDesk desk{e.flight, "A1", {}};
    auto pass = desk.checkIn(ticket, 2);
    expectError<BoardingError>([&] { desk.checkIn(ticket, 2); });
    BoardingList boarding{gate, 1, {}};
    CHECK(boarding.missing(desk) == 1);
    e.flight.openBoarding();
    expectError<BoardingError>([&] { boarding.admit(pass); });
    boarding.currentGroup = 2;
    boarding.admit(pass);
    CHECK(boarding.missing(desk) == 0);
    expectError<BoardingError>([&] { boarding.admit(pass); });
    e.flight.depart();
    BagClaim claim{1, e.flight, {}};
    expectError<BaggageError>([&] { claim.handOver({"X", 9, e.anna}, ticket, drop); });
    claim.handOver(bag, ticket, drop);
    CHECK(claim.delivered(bag));
    expectError<BaggageError>([&] { claim.handOver(bag, ticket, drop); });
}

void testAirportServices() {
    Example e;
    LostItem item{"Зонт", "A1", e.anna};
    expectError<BaggageError>([&] { item.resolve("Шапка", "A1"); });
    item.resolve("Зонт", "A1");
    CHECK(item.closed && !item.matches("Зонт", "A1"));
    WaitingList list{e.flight, 2, {}};
    list.join(e.anna);
    expectError<BookingError>([&] { list.join(e.anna); });
    CHECK(list.invite() == "P1");
    expectError<BookingError>([&] { list.invite(); });
    Lounge lounge{"Бизнес", 10};
    lounge.enter(10);
    expectError<BookingError>([&] { lounge.enter(1); });
    lounge.leave(9);
    CHECK(lounge.visitors == 1);
    expectError<BookingError>([&] { lounge.leave(2); });
    TransferBus bus{"B1", 10, 5};
    CHECK(bus.tripsFor(20) == 2 && bus.timeFor(21) == 15);
    expectError<ScheduleError>([&] { bus.timeFor(-1); });
}

void testCrew() {
    Example e;
    Pilot pilot{{"Иван", 1, 50}, {"E175", 20260101, 20270101}, 99, 100};
    Attendant member{{"Анна", 2, 20}, "ru", 20270101, 10};
    Crew crew{pilot, e.plane, e.day, {}};
    CHECK(!crew.ready(1));
    pilot.logHours(1);
    crew.enlist(member);
    CHECK(crew.ready(1) && member.canAssist("ru", e.day));
    expectError<CrewError>([&] { crew.enlist(member); });
    expectError<CrewError>([&] { pilot.logHours(0); });
    member.trainingUntil = 20260101;
    expectError<CrewError>([&] { crew.enlist(member); });
    Roster roster{"Экипажи", e.day, {}};
    roster.schedule({pilot, 480, 720});
    roster.schedule({pilot, 720, 780});
    expectError<ScheduleError>([&] { roster.schedule({pilot, 700, 740}); });
    expectError<ScheduleError>([&] { roster.schedule({pilot, 700, 700}); });
    CHECK(roster.workedMinutes(pilot) == 300);
    Payroll payroll{pilot, 5, 1, 30};
    CHECK(payroll.grossPay() == 380);
    expectError<CrewError>([&] { pilot.pay(-1); });
    LeaveRequest leave{pilot, 7, 10};
    CHECK(leave.length() == 4 && leave.covers(10) && !leave.covers(11));
}

void testOnboardServices() {
    Example e;
    Ticket ticket = e.buy();
    MealStock stock{{"Овощи", 15, true}, 4, 2};
    MealOrder order{ticket, true, 2};
    CHECK(order.forFlight(e.flight) && order.charge(stock) == 30);
    CHECK(stock.needsOrder() && stock.shortage(5) == 3);
    expectError<StockError>([&] { stock.serve(3); });
    stock.meal.vegetarian = false;
    expectError<StockError>([&] { order.charge(stock); });
    expectError<StockError>([&] { stock.meal.priceFor(-1); });
    Survey survey{e.flight, "Питание", {}};
    CHECK(survey.average() == 0);
    Feedback feedback{ticket, 2, "Холодно"};
    survey.submit(feedback);
    CHECK(feedback.needsReply() && survey.average() == 2);
    expectError<BookingError>([&] { survey.submit(feedback); });
    expectError<BookingError>([&] { survey.submit({ticket, 6, ""}); });
}

void testGroundServices() {
    Example e;
    Cargo cargo{"Почта", 4, 10};
    CargoHold hold{e.flight, 50, {}};
    hold.load(cargo);
    CHECK(hold.spareKg() == 10 && cargo.freightCost(3) == 120);
    expectError<StockError>([&] { hold.load(cargo); });
    Inspection inspection{e.plane, 100, 25};
    CHECK(inspection.due(125) && !inspection.due(124));
    MaintenanceLog log{e.plane, "MSQ", {}};
    expectError<ScheduleError>([&] { log.sinceLast(150); });
    log.record(inspection, 125);
    CHECK(log.sinceLast(140) == 15);
    expectError<ScheduleError>([&] { log.record(inspection, 125); });
    expectError<ScheduleError>([&] { log.record(inspection, 99); });
    CleaningTask cleaning{e.plane, 5, 3};
    CHECK(cleaning.workMinutes() == 10 && cleaning.elapsedMinutes() == 4);
    cleaning.teamSize = 0;
    expectError<CrewError>([&] { cleaning.elapsedMinutes(); });
}

int main() {
    try {
        testSchedule();
        testSales();
        testTerminal();
        testAirportServices();
        testCrew();
        testOnboardServices();
        testGroundServices();
        cout << "7 test groups passed\n";
    } catch (const exception& error) {
        cerr << error.what() << '\n';
        return 1;
    }
}
