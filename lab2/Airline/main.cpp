#include "terminal.h"
#include <iostream>
#include <optional>
#include <sstream>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace air;
using namespace std;

string readLine(const string& prompt) {
    cout << prompt;
    string value;
    if (!getline(cin, value)) throw ios_base::failure("Конец ввода");
    return value;
}

int readNumber(const string& prompt) {
    istringstream input(readLine(prompt));
    int value;
    char extra;
    if (!(input >> value) || (input >> extra)) throw AirlineError("Введите целое число");
    return value;
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    Aircraft plane{"EW-101", "Embraer", 2, "AB"};
    Route route{{"MSQ", "Минск", "BY"}, {"LED", "Санкт-Петербург", "RU"}, 700};
    Flight flight{"AV101", route, 600, 90, SeatMap(plane)};
    Passenger passenger{"Анна Иванова", 20040512, {"DEMO-01", "BY", 20300512}};
    constexpr int flightDay = 20261205;
    EconomyFare economy;
    BusinessFare business;
    TicketOffice office{"AV"};
    Gate gate{"A", 1};
    gate.assign(flight);
    CheckInDesk desk{flight, "A1", {}};
    BoardingList boarding{gate, 1, {}};
    BagDrop drop{flight, 32, {}};
    optional<Ticket> ticket;
    optional<BoardingPass> pass;
    const Fare* selected = nullptr;
    cout << "Учебная касса. Пассажир: " << passenger.name << '\n';
    while (true) {
        try {
            cout << "\n1 Рейс и места   2 Купить билет   3 Сдать багаж\n"
                         "4 Регистрация    5 Открыть посадку    6 Пройти на борт    0 Выход\n";
            int choice = readNumber("> ");
            if (choice == 0) return 0;
            switch (choice) {
            case 1:
                cout << flight.number << ": " << route.origin.city << " — " << route.destination.city
                          << ", статус: " << flight.status << "\nСвободные места:";
                for (const auto& seat : plane.layout()) {
                    if (flight.seats.available(seat)) cout << ' ' << seat;
                }
                cout << '\n';
                break;
            case 2: {
                if (ticket) throw BookingError("У пассажира уже есть билет");
                cout << "1 Эконом — " << office.quote(economy, route)
                          << ", 2 Бизнес — " << office.quote(business, route) << " руб.\n";
                int type = readNumber("Тариф: ");
                if (type != 1 && type != 2) throw BookingError("Выберите тариф 1 или 2");
                selected = &economy;
                if (type == 2) selected = &business;
                auto seat = readLine("Место (например, 1A, латиницей): ");
                int cash = readNumber("Сумма в рублях: ");
                ticket.emplace(office.sell(flight, passenger, *selected, seat, cash, flightDay));
                cout << "Билет " << ticket->id << ", место " << seat << ", сдача " << cash - ticket->paid << " руб.\n";
                break;
            }
            case 3: {
                if (!ticket) throw BookingError("Сначала купите билет");
                auto tag = readLine("Бирка: ");
                Bag bag{tag, readNumber("Масса, кг: "), passenger};
                drop.accept(*ticket, bag);
                cout << "Багаж принят. Доплата за перевес: " << bag.extraFee(*selected, 5) << " руб.\n";
                break;
            }
            case 4:
                if (!ticket) throw BookingError("Сначала купите билет");
                pass.emplace(desk.checkIn(*ticket, 1));
                cout << "Посадочный талон, выход " << pass->gate << '\n';
                break;
            case 5:
                flight.openBoarding();
                cout << "Идёт посадка\n";
                break;
            case 6:
                if (!pass) throw BoardingError("Сначала пройдите регистрацию");
                boarding.admit(*pass);
                cout << "Пассажир на борту\n";
                break;
            default:
                cout << "Нет такого пункта\n";
            }
        } catch (const AirlineError& error) {
            cout << error.what() << '\n';
        } catch (const ios_base::failure&) {
            return 0;
        }
    }
}
