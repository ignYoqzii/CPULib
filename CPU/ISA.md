# ISA Specification (16-bit Instructions)

Each instruction is encoded as:

```text
[4-bit Opcode][4-bit Operand A][8-bit Operand B]
```

Instructions are stored as two little-endian bytes. Operand A identifies `Rd`
or `Rc`. Operand B is either an unsigned eight-bit constant or the index of
`Rs`; when it identifies a register, its valid range is `0x00` through `0x0F`.
Addition and subtraction wrap modulo 2^16. Memory load and store instructions
transfer one little-endian 16-bit value.

## Instruction Set (CPU-visible binary specification)

| **Opcode**   | **CPU Behavior**             |
|--------------|------------------------------|
| 0b0000 (0x0) | `Rd <- Rs`                    |
| 0b0001 (0x1) | `Rd <- Const`                 |
| 0b0010 (0x2) | `Rd <- Rd + Rs`               |
| 0b0011 (0x3) | `Rd <- Rd + Const`            |
| 0b0100 (0x4) | `Rd <- Rd - Rs`               |
| 0b0101 (0x5) | `Rd <- Rd - Const`            |
| 0b0110 (0x6) | `Rd <- Rd & Rs`               |
| 0b0111 (0x7) | `Rd <- Rd & Const`            |
| 0b1000 (0x8) | `Rd <- Rd \| Rs`              |
| 0b1001 (0x9) | `Rd <- Rd \| Const`           |
| 0b1010 (0xA) | `PC <- Rs`                    |
| 0b1011 (0xB) | If `Rc == 0`, then `PC <- Rs` |
| 0b1100 (0xC) | If `Rc != 0`, then `PC <- Rs` |
| 0b1101 (0xD) | `memory[Rd] <- Rs`            |
| 0b1110 (0xE) | `Rd <- memory[Rs]`            |
| 0b1111 (0xF) | `halt()`                      |
