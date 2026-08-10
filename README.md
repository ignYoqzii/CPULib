# CPULib

### A tiny 16-bit computer you can explore, run, and build upon

CPULib is a small educational CPU emulator written in modern C++. It recreates
the essential parts of a simple computer: a processor, registers, memory, and a
bus that connects everything together.

The project is intentionally compact. It is designed to make the basic ideas
behind a CPU easy to follow without the complexity of a real-world processor.

## What it does

CPULib follows the classic CPU cycle:

1. **Fetch** the next instruction from memory.
2. **Decode** it into an operation and its operands.
3. **Execute** the operation.
4. Repeat until the program reaches **HALT**.

Programs can move values between registers, perform arithmetic and bitwise
operations, jump to other instructions, and read or write memory.

## Instruction set

The CPU understands sixteen instructions:

- Move a register or constant
- Add and subtract
- Bitwise AND / OR
- Jump unconditionally
- Jump when a register is zero or nonzero
- Load from memory
- Store to memory
- Halt the CPU

Every instruction fits into one 16-bit word:

The complete binary specification is available in
[CPU/ISA.md](CPU/ISA.md).

## Memory and devices

The CPU communicates with memory through a shared bus.

- **ROM** holds the program and begins at address `0x0000`.
- **RAM** stores values that can change while a program runs.
- **Custom devices** can be connected by implementing the bus-device interface.

Invalid mappings, unmapped addresses, and invalid register references produce
clear faults instead of silently accessing unsafe memory.

## Try it

CPULib requires a C++23 compiler and CMake 3.23 or newer.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

To use it inside another CMake project:

```cmake
add_subdirectory(path/to/CPULib)
target_link_libraries(your_project PRIVATE CPULib)
```

## Project goals

CPULib is built for:

- Learning how CPUs fetch, decode, and execute instructions
- Experimenting with a small custom instruction set
- Practising emulator and virtual-machine development
- Serving as a foundation for an assembler, debugger, or visual simulator

The focus is clarity and predictable behavior rather than performance or
hardware-accurate timing.

## Current scope

The core CPU, bus, RAM, ROM, fault handling, and automated test setup are in
place. Features such as interrupts, timing simulation, an assembler, and an
interactive debugger are outside the current scope.
