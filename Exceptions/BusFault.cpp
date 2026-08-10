#include "BusFault.h"

namespace CPULib::Exceptions {
    BusFault::BusFault(const std::string& message) : std::runtime_error(message) {}
}
