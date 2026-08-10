#include "CPUFault.h"

namespace CPULib::Exceptions {
    CPUFault::CPUFault(const std::string& message) : std::runtime_error(message) {}
}
