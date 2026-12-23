#include "cpu.hpp"
#include <cassert>
#include <iostream>

int main() {
    CPU c;
    c.load({1,250,2,10,3,100,255}); c.run();
    assert(c.mem[100] == 4 && c.carry && !c.zero);
    c.load({1,5,5,5,9,8,1,9,255}); c.run();
    assert(c.a == 0 && c.zero && c.carry);
    c.load({1,0,5,1,255}); c.run();
    assert(c.a == 255 && !c.carry);
    c.load({1,15,6,3,7,3,255}); c.run();
    assert(c.a == 0 && c.zero);
    c.load({1,44,3,100,1,0,4,100,255}); c.run();
    assert(c.a == 44);
    c.load({8,0});
    try { c.run(10); assert(false); } catch (const std::runtime_error&) {}
    c.load({0});
    try { c.step(); assert(false); } catch (const std::runtime_error&) {}
    std::cout << "7 CPU test scenarios passed\n";
}
