#include <iostream>
#include <cstdint>
#include <vector>
using namespace std;

int main() {

    vector<uint32_t> program = {
    0xff800293,   // addi  x5,  x0, -8
    0x02a2f393,   // andi  x7,  x5, 42
    0x02a2e413,   // ori   x8,  x5, 42
    0x02a2c493,   // xori  x9,  x5, 42
    0x00a29513,   // slli  x10, x5, 10
    0x00a2d593,   // srli  x11, x5, 10
    0x40a2d613,   // srai  x12, x5, 10
    0x02a2a693,   // slti  x13, x5, 42
    0x02a2b713,   // sltiu x14, x5, 42
    0xfff2b793    // sltiu x15, x5, -1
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
        case (0x13):
            switch (funct3)
            {
            case (0x0) : // addi rd rs1 imm
                reg[rd] = reg[rs1] + imm;
                break;
            case (0x1) : // slli rd rs1 imm -> shift left logical
                reg[rd] = reg[rs1] << (imm & 0x1f);
                break;
            case (0x2) : // slti rd rs1 imm -> set less than
                if((int32_t)reg[rs1] < imm) reg[rd] = 1;
                else reg[rd] = 0;
                break;
            case (0x3) : // sltiu rd rs1 imm -> set less than unsigned
                if(reg[rs1] < (uint32_t)imm) reg[rd] = 1;
                else reg[rd] = 0;
                break;
            case (0x4) : // xori rd rs1 imm
                reg[rd] = reg[rs1] ^ imm;
                break;
            case (0x5) :
                switch (funct7)
                {
                case (0x0) : // srli rd rs1 imm -> shift right logical
                    reg[rd] = reg[rs1] >> (imm & 0x1f);
                    break;
                case (0x20) : // srai rd rs1 imm -> shift right arithmetic
                    reg[rd] = (int32_t)reg[rs1] >> (imm & 0x1f);
                    break;
                default: cout << "ERROR 0x13 0x5\n";
                    break;
                }
                break;
            case (0x6) : // ori rd rs1 imm
                reg[rd] = reg[rs1] | imm;
                break;
            case (0x7) : // andi rd rs1 imm
                reg[rd] = reg[rs1] & imm;
                break;
            default: cout << "ERROR 0x13\n";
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
