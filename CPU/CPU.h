#pragma once

#include "Bus/Bus.h"
#include "CPU/Instruction.h"
#include "CPU/Register.h"

#include <array>
#include <cstddef>
#include <cstdint>

namespace CPULib::CPU {
    /**
     * @class CPU
     * @brief Represents a 16-bit CPU with 16 registers.
     *
     * Register 15 is the program counter.
     * Instructions and data are accessed through the attached Bus.
     */
    class CPU {
    public:
        static constexpr std::size_t REGISTER_COUNT = 16; ///< Number of CPU registers.
        static constexpr std::size_t PROGRAM_COUNTER_INDEX = 15; ///< Register index of PC.

        /**
         * @brief Connects the CPU to a bus.
         * @param bus Bus used for instruction and data access; must outlive the CPU.
         */
        explicit CPU(Bus::Bus& bus);

        /** @brief CPU state cannot be copy-constructed. */
        CPU(const CPU&) = delete;

        /** @brief CPU state cannot be copy-assigned. */
        CPU& operator=(const CPU&) = delete;

        /** @brief If the CPU is halted or not. */
        [[nodiscard]] bool isHalted() const noexcept;

        /**
         * @brief Returns the selected register's value.
         * @param index Register index.
         * @return The selected register's value.
         * @throws Exceptions::CPUFault If index is outside the register file.
         */
        [[nodiscard]] uint16_t getRegisterValue(uint8_t index) const;

        /** @brief Resets the CPU to its initial idle state. */
        void reset() noexcept;

        /**
         * @brief Fetches, decodes, and executes one instruction.
         */
        void step();

        /**
         * @brief Executes instructions until opcode 0xF (HALT) is encountered.
         */
        void run();
    private:
        Bus::Bus& m_bus; ///< Bus used for all CPU memory accesses.
        std::array<Register, REGISTER_COUNT> m_registers{}; ///< CPU register file.
        Register& m_programCounter = m_registers[PROGRAM_COUNTER_INDEX]; ///< Program counter alias.

        bool m_halted = false; ///< If the CPU is currently halted.

        /** @brief Halts the CPU. */
        void halt() noexcept;

        /**
         * @brief Returns a register by index.
         * @param index Register index.
         * @return The selected register.
         * @throws Exceptions::CPUFault If index is outside the register file.
         */
        [[nodiscard]] Register& r(uint8_t index);

        /** @copydoc r(uint8_t) */
        [[nodiscard]] const Register& r(uint8_t index) const;

        /**
         * @brief Reads the encoded instruction at PC and advances PC.
         * @return The encoded 16-bit instruction.
         */
        [[nodiscard]] uint16_t fetch();

        /**
         * @brief Separates an encoded instruction into opcode and operands.
         * @param encoded Encoded 16-bit instruction.
         * @return The decoded instruction fields.
         */
        [[nodiscard]] static Instruction decode(uint16_t encoded);

        /**
         * @brief Executes a decoded instruction.
         * @param instruction Decoded instruction to execute.
         */
        void execute(const Instruction& instruction);
    };
}
