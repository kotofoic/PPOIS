#pragma once

#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

namespace air {

using namespace std;

struct AirlineError : runtime_error {
    using runtime_error::runtime_error;
};

struct RouteError : AirlineError {
    using AirlineError::AirlineError;
};

struct SeatError : AirlineError {
    using AirlineError::AirlineError;
};

struct FlightError : AirlineError {
    using AirlineError::AirlineError;
};

struct BookingError : AirlineError {
    using AirlineError::AirlineError;
};

struct PaymentError : AirlineError {
    using AirlineError::AirlineError;
};

struct DocumentError : AirlineError {
    using AirlineError::AirlineError;
};

struct BaggageError : AirlineError {
    using AirlineError::AirlineError;
};

struct BoardingError : AirlineError {
    using AirlineError::AirlineError;
};

struct CrewError : AirlineError {
    using AirlineError::AirlineError;
};

struct StockError : AirlineError {
    using AirlineError::AirlineError;
};

struct PointsError : AirlineError {
    using AirlineError::AirlineError;
};

struct ScheduleError : AirlineError {
    using AirlineError::AirlineError;
};

} // namespace air
