#ifndef PPOIS_LAB1_POST_MACHINE_ERROR_H
#define PPOIS_LAB1_POST_MACHINE_ERROR_H

#include <stdexcept>
#include <string>

namespace post {

class PostMachineError : public std::runtime_error {
public:
    explicit PostMachineError(const std::string& message) : std::runtime_error(message) {}
};

}

#endif
