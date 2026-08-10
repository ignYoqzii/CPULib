#include "CPU/CPU.h"
#include "Exceptions/CPUFault.h"

#include <format>

namespace CPULib::CPU {
    uint16_t CPU::fetch() {
        const uint16_t address = m_programCounter.getValue();

        if ((address & 0x0001) != 0) {
            throw Exceptions::CPUFault(
                std::format(
                    "Attempted to fetch instruction at misaligned address 0x{:04X}. Instructions must start at even addresses.",
                    address
                    )
                    );
        }

        const uint16_t encoded = m_bus.read16(address);

        m_programCounter.setValue(static_cast<uint16_t>(address + INSTRUCTION_SIZE));
        return encoded;
    }
}
