#include "CPU/CPU.h"

namespace CPULib::CPU {
    Instruction CPU::decode(const uint16_t encoded) {
        return {
            .opcode = static_cast<uint8_t>((encoded >> 12) & 0x0F),
            .operandA = static_cast<uint8_t>((encoded >> 8) & 0x0F),
            .operandB = static_cast<uint8_t>(encoded & 0xFF)
        };
    }
}
