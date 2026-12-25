#pragma once

#include "sales.h"

namespace air {

using namespace std;

struct Itinerary {
    string code;
    int minimumTransfer;
    vector<const Flight*> legs;
    void append(const Flight& flight);
    int travelMinutes() const;
    int totalFare(const Fare& fare) const;
    int timeOnGround() const;
    bool visits(const Airport& airport) const;
};

} // namespace air
