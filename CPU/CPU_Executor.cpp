#include "CPU/CPU.h"

namespace CPULib::CPU {
    void CPU::execute(const Instruction& instruction) {
        const uint8_t opcode = instruction.opcode;
        const uint8_t operandA = instruction.operandA;
        const uint8_t operandB = instruction.operandB;

        switch (opcode) {
            case 0x0:
                r(operandA).setValue(r(operandB).getValue());
                break;
            case 0x1:
                r(operandA).setValue(operandB);
                break;
            case 0x2:
                r(operandA).setValue(
                    r(operandA).getValue() + r(operandB).getValue()
                );
                break;
            case 0x3:
                r(operandA).setValue(r(operandA).getValue() + operandB);
                break;
            case 0x4:
                r(operandA).setValue(
                    r(operandA).getValue() - r(operandB).getValue()
                );
                break;
            case 0x5:
                r(operandA).setValue(r(operandA).getValue() - operandB);
                break;
            case 0x6:
                r(operandA).setValue(
                    r(operandA).getValue() & r(operandB).getValue()
                );
                break;
            case 0x7:
                r(operandA).setValue(r(operandA).getValue() & operandB);
                break;
            case 0x8:
                r(operandA).setValue(
                    r(operandA).getValue() | r(operandB).getValue()
                );
                break;
            case 0x9:
                r(operandA).setValue(r(operandA).getValue() | operandB);
                break;
            case 0xA:
                m_programCounter.setValue(r(operandB).getValue());
                break;
            case 0xB:
                if (r(operandA).getValue() == 0x0000) {
                    m_programCounter.setValue(r(operandB).getValue());
                }
                break;
            case 0xC:
                if (r(operandA).getValue() != 0x0000) {
                    m_programCounter.setValue(r(operandB).getValue());
                }
                break;
            case 0xD:
                m_bus.write16(r(operandA).getValue(), r(operandB).getValue());
                break;
            case 0xE:
                r(operandA).setValue(m_bus.read16(r(operandB).getValue()));
                break;
            case 0xF:
                halt();
                break;
            default:
                break;
        }
    }
}
