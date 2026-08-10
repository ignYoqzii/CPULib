#pragma once

#include <stdexcept>
#include <string>

namespace CPULib::Exceptions {
    class BusFault : public std::runtime_error {
    public:
        explicit BusFault(const std::string& message);
    };
}
