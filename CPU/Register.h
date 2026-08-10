#pragma once

#include <cstdint>

namespace CPULib::CPU {
    /**
     * @class Register
     * @brief Represents a 16-bit CPU register.
     *
     * This class models a hardware register inside the CPU. A register stores
     * a 16-bit value and provides simple read/write access.
     */
    class Register {
    public:
        /** @brief Creates a register initialized to zero. */
        Register() = default;

        /**
         * @brief Reads the current value stored in the register.
         * @return The 16-bit register value.
         */
        [[nodiscard]] uint16_t getValue() const;

        /**
         * @brief Writes a new value into the register.
         * @param value The 16-bit value to store.
         */
        void setValue(uint16_t value);
    private:
        uint16_t m_value = 0x0000; ///< Stored 16-bit value.
    };
}
