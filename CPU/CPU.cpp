#include "CPU/CPU.h"
#include "Exceptions/CPUFault.h"

#include <format>

namespace CPULib::CPU {
    CPU::CPU(Bus::Bus& bus) : m_bus(bus) {}

    bool CPU::isHalted() const noexcept {
        return m_halted;
    }

    uint16_t CPU::getRegisterValue(const uint8_t index) const {
        return r(index).getValue();
    }

    void CPU::reset() noexcept {
        m_registers = {};
        m_halted = false;
    }

    void CPU::step() {
        if (m_halted) {
            return;
        }

        execute(decode(fetch()));
    }

    void CPU::run() {
        while (!m_halted) {
            step();
        }
    }

    void CPU::halt() noexcept {
        m_halted = true;
    }

    Register& CPU::r(const uint8_t index) {
        if (index >= REGISTER_COUNT) {
            throw Exceptions::CPUFault(
                std::format(
                    "Register index {} is out of range (max = {}).",
                    static_cast<unsigned int>(index),
                    REGISTER_COUNT - 1
                )
            );
        }
        return m_registers[index];
    }

    const Register& CPU::r(const uint8_t index) const {
        if (index >= REGISTER_COUNT) {
            throw Exceptions::CPUFault(
                std::format(
                    "Register index {} is out of range (max = {}).",
                    static_cast<unsigned int>(index),
                    REGISTER_COUNT - 1
                )
            );
        }
        return m_registers[index];
    }
}
