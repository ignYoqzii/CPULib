#pragma once

#include <cstdint>

namespace CPULib::CPU {
    /** @brief Size of an encoded instruction in bytes. */
    static constexpr uint16_t INSTRUCTION_SIZE = 2;

    /**
     * @brief Represents a fully decoded CPU instruction.
     */
    struct Instruction {
        uint8_t opcode;   ///< Operation to execute (4 bits).
        uint8_t operandA; ///< Four-bit register index (4 bits).
        uint8_t operandB; ///< Register index or eight-bit constant (8 bits).
    };
}
