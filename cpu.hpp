#pragma once
#include <array>
#include <cstdint>
#include <stdexcept>
#include <vector>

// Small invented instruction set; byte arithmetic wraps modulo 256.
struct CPU {
    std::array<uint8_t, 256> mem{};
    uint8_t a = 0, pc = 0;
    bool halted = false, carry = false, zero = true;
    unsigned cycles = 0;

    void load(const std::vector<uint8_t>& program) {
        if (program.size() > mem.size()) throw std::invalid_argument("program too large");
        *this = CPU{};
        for (std::size_t i = 0; i < program.size(); ++i) mem[i] = program[i];
    }

    uint8_t fetch() { return mem[pc++]; }
    void flags() { zero = (a == 0); }

    void step() {
        if (halted) return;
        ++cycles;
        switch (fetch()) {
            case 0x01: a = fetch(); flags(); break; // LDI
            case 0x02: { // ADDI
                unsigned sum = unsigned(a) + fetch();
                carry = sum > 255;
                a = static_cast<uint8_t>(sum);
                flags(); break;
            }
            case 0x03: mem[fetch()] = a; break; // STA
            case 0x04: a = mem[fetch()]; flags(); break; // LDA
            case 0x05: { // SUBI; carry means no borrow
                uint8_t rhs = fetch();
                carry = a >= rhs;
                a = static_cast<uint8_t>(int(a) - int(rhs));
                flags(); break;
            }
            case 0x06: a &= fetch(); flags(); break; // ANDI
            case 0x07: a ^= fetch(); flags(); break; // XORI
            case 0x08: { uint8_t target = fetch(); pc = target; break; } // JMP
            case 0x09: { uint8_t target = fetch(); if (zero) pc = target; break; } // JZ
            case 0xff: halted = true; break;
            default: throw std::runtime_error("invalid opcode");
        }
    }

    unsigned run(unsigned budget = 1000) {
        unsigned steps = 0;
        while (!halted && steps < budget) { step(); ++steps; }
        if (!halted) throw std::runtime_error("instruction budget exceeded");
        return steps;
    }
};
