#include "cpu.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main(int argc, char** argv) {
    try {
        // Increment memory[100] three times; countdown in memory[101].
        std::vector<uint8_t> program = {
            1,0,3,100,1,3,3,101,4,100,2,1,3,100,
            4,101,5,1,3,101,9,24,8,8,255
        }; // Counts to 3 by incrementing an accumulator.
        if (argc > 2) throw std::invalid_argument("usage: demo [hex-program.txt]");
        if (argc == 2) {
            std::ifstream in(argv[1]);
            if (!in) throw std::runtime_error("cannot open program");
            program.clear();
            std::string token;
            while (in >> token) {
                std::size_t parsed = 0;
                unsigned long value = std::stoul(token, &parsed, 16);
                if (parsed != token.size() || value > 255) throw std::invalid_argument("invalid hex byte");
                program.push_back(static_cast<uint8_t>(value));
            }
            if (program.empty()) throw std::invalid_argument("empty program");
        }
        CPU cpu;
        cpu.load(program);
        std::cout << "step,pc,accumulator,zero,carry\n";
        for (unsigned i = 0; !cpu.halted && i < 1000; ++i) {
            cpu.step();
            std::cout << cpu.cycles << ',' << int(cpu.pc) << ',' << int(cpu.a)
                      << ',' << cpu.zero << ',' << cpu.carry << '\n';
        }
        if (!cpu.halted) throw std::runtime_error("instruction budget exceeded");
        std::cerr << "Memory[100] = " << int(cpu.mem[100]) << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
