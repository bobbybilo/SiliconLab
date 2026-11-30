#include <array>
#include <cstdint>
#include <cassert>
#include <iostream>
struct CPU{std::array<uint8_t,256> mem{};uint8_t a=0,pc=0;bool halted=false;void step(){auto op=mem[pc++];switch(op){case 1:a=mem[pc++];break;case 2:a+=mem[pc++];break;case 3:mem[mem[pc++]]=a;break;case 255:halted=true;break;default:throw "invalid opcode";}}};
int main(){CPU c;c.mem={1,250,2,10,3,100,255};for(int i=0;i<20&&!c.halted;i++)c.step();assert(c.halted&&c.mem[100]==4);std::cout<<int(c.mem[100])<<'\n';}
