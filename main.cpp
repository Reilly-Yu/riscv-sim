#include <iostream>
#include <cstdint>
#include <vector>
using namespace std;

int main() {

    vector<uint32_t> program = {
    0x00500293,   // addi x5, x0, 5
    0x00700313,   // addi x6, x0, 7
    0x006283b3,   // add  x7, x5, x6
    0x40628433    // sub  x8, x5, x6  
    };
    uint32_t pc = 0;
    uint32_t reg[32] = {};

    while(pc < program.size() * 4) {
        uint32_t inst = program[pc/4];
        uint32_t opcode = inst & 0x7f;    
        uint32_t rd =  (inst >> 7) & 0x1f;
        uint32_t funct3 = (inst >> 12) & 0x7;
        uint32_t funct7 = (inst >> 25);
        uint32_t rs1 = (inst >> 15) & 0x1f;
        uint32_t rs2 = (inst >> 20) & 0x1f;
        int32_t imm = ((int32_t)inst >> 20);
        if (opcode == 0x13 && funct3 == 0) {
            reg[rd] = reg[rs1] + imm;
        }
        else if (opcode == 0x33 && funct3 == 0 && funct7 == 0x00) {
            reg[rd] = reg[rs1] + reg[rs2];
        }
        else if (opcode == 0x33 && funct3 == 0 && funct7 == 0x20) {
            reg[rd] = reg[rs1] - reg[rs2];
        }
        reg[0] = 0;                      
        pc = pc + 4;
        
    }
    cout << "x5 = " << (int32_t)reg[5] << "\n";
    cout << "x6 = " << (int32_t)reg[6] << "\n";
    cout << "x7 = " << (int32_t)reg[7] << "\n";
    cout << "x8 = " << (int32_t)reg[8] << "\n";
}