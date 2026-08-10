#include <gtest/gtest.h>
#include <vector>

#include "CPU/CPU.h"
#include "Bus/Bus.h"
#include "Memory/ROM.h"
#include "Memory/RAM.h"

using namespace CPULib;

TEST(CPUTest, ExecuteProgram_ProducesExpectedResults) {
    Memory::ROM rom(0x8000);
    Memory::RAM ram(0x8000);
    Bus::Bus bus;

    bus.mapDevice(rom);
    bus.mapDevice(ram);

    const std::vector<uint8_t> program{
        0x04, 0x10, // MOV R0, #0x04
        0x05, 0x11, // MOV R1, #0x05
        0x01, 0x20, // ADD R0, R1
        0x00, 0xF0 // HLT
    };

    rom.load(program);

    CPU::CPU cpu(bus);
    cpu.run();

    EXPECT_TRUE(cpu.isHalted());
    EXPECT_EQ(cpu.getRegisterValue(0x0), 0x0009);
    EXPECT_EQ(cpu.getRegisterValue(0x1), 0x0005);
    EXPECT_EQ(cpu.getRegisterValue(CPU::CPU::PROGRAM_COUNTER_INDEX), 0x0008);
}
