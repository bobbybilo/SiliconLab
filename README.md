# SiliconLab — 8-bit CPU Emulator

AI-assisted educational C++ project for exploring instruction decoding, registers, flags, memory and branching. This is an instruction-level software emulator, not a physical CPU or cycle-accurate hardware simulator.

## Architecture

```mermaid
flowchart LR
  PC[8-bit program counter] --> M[256-byte memory]
  M --> D[Instruction decoder]
  D --> A[Accumulator and ALU]
  A --> F[Zero and carry flags]
  A --> M
  F --> PC
```

| Opcode (hex) | Instruction | Effect |
|---|---|---|
| 01 | LDI imm | Load immediate |
| 02 | ADDI imm | Add immediate, set carry on overflow |
| 03 | STA addr | Store accumulator |
| 04 | LDA addr | Read memory |
| 05 | SUBI imm | Subtract, carry means no borrow |
| 06 | ANDI imm | Bitwise AND |
| 07 | XORI imm | Bitwise XOR |
| 08 | JMP addr | Unconditional jump |
| 09 | JZ addr | Jump if zero flag set |
| FF | HALT | Stop execution |

Arithmetic wraps modulo 256. PC wraps at 256; code and data share memory. Zero updates on accumulator operations; carry is updated only by add/subtract.

## Build, run and test

```sh
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o demo
./demo > trace.csv
g++ -std=c++17 -Wall -Wextra -pedantic tests.cpp -o tests
./tests
```

Default workload increments a memory location three times using a countdown and conditional branch (final memory[100] = 3). The trace exposes the register and flag state after each instruction. To load your own program, put whitespace-separated hex bytes in a file, e.g. `01 FA 02 0A 03 64 FF`, then run `./demo program.txt`.

Seven test scenarios cover wraparound, zero branching, borrow, bitwise logic, store/load, infinite-loop budget and invalid opcodes.

## Limitations and next steps

The ISA is invented; no pipeline, clock-level timing, interrupts or external devices are modeled. Next: assemble mnemonics and labels into bytecode, then implement the ALU in Verilog and compare outputs.
