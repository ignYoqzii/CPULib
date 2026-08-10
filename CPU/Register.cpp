#include "CPU/Register.h"

namespace CPULib::CPU {
    uint16_t Register::getValue() const {
        return m_value;
    }

    void Register::setValue(const uint16_t value) {
        m_value = value;
    }
}
