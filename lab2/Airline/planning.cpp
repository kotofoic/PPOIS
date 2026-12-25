#include "planning.h"

namespace air {

void Itinerary::append(const Flight& flight) {
    if (!legs.empty()) {
        Connection connection{*legs.back(), flight, minimumTransfer};
        if (!connection.possible()) throw ScheduleError("Рейсы не стыкуются");
    }
    legs.push_back(&flight);
}

int Itinerary::travelMinutes() const {
    if (legs.empty()) return 0;
    return legs.back()->arrival() - legs.front()->departure;
}

int Itinerary::totalFare(const Fare& fare) const {
    int total = 0;
    for (auto flight : legs) total += fare.price(flight->route);
    return total;
}

int Itinerary::timeOnGround() const {
    int minutes = travelMinutes();
    for (auto flight : legs) minutes -= flight->duration;
    return minutes;
}

bool Itinerary::visits(const Airport& airport) const {
    for (auto flight : legs) {
        if (flight->route.origin.code == airport.code || flight->route.destination.code == airport.code) return true;
    }
    return false;
}

} // namespace air
