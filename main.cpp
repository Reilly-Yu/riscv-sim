#include <iostream>
#include <cstdint>
#include <vector>
using namespace std;

int main() {

    vector<uint32_t> program = {
    0x006283b3,   // add  x7,  x5, x6
    0x40628433,   // sub  x8,  x5, x6
    0x006294b3,   // sll  x9,  x5, x6
    0x0062a533,   // slt  x10, x5, x6
    0x0062b5b3,   // sltu x11, x5, x6
    0x0062c633,   // xor  x12, x5, x6
    0x0062d6b3,   // srl  x13, x5, x6
    0x4062d733,   // sra  x14, x5, x6
    0x0062e7b3,   // or   x15, x5, x6
    0x0062f833    // and  x16, x5, x6  
    };
    uint32_t pc = 0;
    uint32_t reg[32] = {};
    reg[5] = -8;
    reg[6] = 42;

    while(pc < program.size() * 4) {
        uint32_t inst = program[pc/4];
        uint32_t opcode = inst & 0x7f;    
        uint32_t rd =  (inst >> 7) & 0x1f;
        uint32_t funct3 = (inst >> 12) & 0x7;
        uint32_t funct7 = (inst >> 25);
        uint32_t rs1 = (inst >> 15) & 0x1f;
        uint32_t rs2 = (inst >> 20) & 0x1f;
        int32_t imm = ((int32_t)inst >> 20);

        switch (opcode)
        {
        case (0x33):
            switch (funct3)
            {
            case (0x0):
                switch (funct7)
                {
                case (0x0): //add rd rs1 rs2
                    reg[rd] = reg[rs1] + reg[rs2];
                    break;
                case (0x20): //sub rd rs1 rs2
                    reg[rd] = reg[rs1] - reg[rs2];
                    break;
                default: cout << "ERROR 0x33 0x0 \n";
                    break;
                }
                break;
            case (0x1) : // sll rd rs1 rs2 -> shift left logical
                reg[rd] = reg[rs1] << (reg[rs2] & 0x1f);
                break;
            case (0x2) : // slt rd rs1 rs2 -> rs1 < rs2 ->> rd <-1
                if((int32_t)reg[rs1] < (int32_t)reg[rs2]) reg[rd] = 1;
                else reg[rd] = 0;
                break;
            case (0x3) : // sltu rd rs1 rs2 -> set less then unsigned
                if(reg[rs1] < reg[rs2]) reg[rd] = 1;
                else reg[rd] = 0;
                break;
            case (0x4) : // xor rd rs1 rs2
                reg[rd] = reg[rs1] ^ reg[rs2];
                break;
            case (0x5) :
                switch (funct7)
                {
                case (0x0) : // srl rd rs1 rs2 shift right logical
                    reg[rd] = reg[rs1] >> (reg[rs2] & 0x1f); 
                    break;
                case (0x20) : // sra rd rs1 rs2 shift right arithmetic
                    reg[rd] = (int32_t)reg[rs1] >> (reg[rs2] & 0x1f);
                    break;
                default: cout << "ERROR 0x33 0x5\n";
                    break;
                }
                break;
            case (0x6) : // or rd rs1 rs2
                reg[rd] = reg[rs1] | reg[rs2];
                break;
            case (0x7) : // and rd rs1 rs2
                reg[rd] = reg[rs1] & reg[rs2];
                break;    
            default: cout << "ERROR 0x33\n";
                break;
            }
            break;
        default: cout << "ERROR\n";
            break;
        }
        

        reg[0] = 0;                      
        pc = pc + 4;
        
    }
    for (int i = 5; i <= 16; i++) cout << "x" << i << " = " << (int32_t)reg[i] << "\n";
}