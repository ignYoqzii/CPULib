#pragma once

#include <stdexcept>
#include <string>

namespace CPULib::Exceptions {
    class CPUFault : public std::runtime_error {
    public:
        explicit CPUFault(const std::string& message);
    };
}
