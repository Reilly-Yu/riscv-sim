#include <iostream>
#include <cstdint>
#include <vector>
using namespace std;

int main() {

    vector<uint32_t> program = {
    0x123452b7,   //  0: lui   x5, 0x12345
    0x67828293,   //  4: addi  x5, x5, 0x678
    0x00001317,   //  8: auipc x6, 1
    0x00c0006f,   // 12: jal   x0, +12       main으로
    0x00a50533,   // 16: add   x10, x10, x10   함수: 2배
    0x00008067,   // 20: jalr  x0, x1, 0       return
    0x00700513,   // 24: addi  x10, x0, 7      main
    0xff5ff0ef,   // 28: jal   x1, -12         함수 호출
    0x00150593    // 32: addi  x11, x10, 1
    };
    uint32_t pc = 0;
    uint32_t reg[32] = {};
    

    while(pc < program.size() * 4) {
        uint32_t next = pc + 4;
        uint32_t inst = program[pc/4];
        uint32_t opcode = inst & 0x7f;    
        uint32_t rd =  (inst >> 7) & 0x1f;
        uint32_t funct3 = (inst >> 12) & 0x7;
        uint32_t funct7 = (inst >> 25);
        uint32_t rs1 = (inst >> 15) & 0x1f;
        uint32_t rs2 = (inst >> 20) & 0x1f;
        int32_t imm = ((int32_t)inst >> 20);
        int32_t immB = ((int32_t)inst >> 31) << 12 
                    | ((inst >> 25) & 0x3f) << 5 
                    | ((inst >> 7) & 0x01) << 11 
                    | ((inst >> 8) & 0xf) << 1;
        uint32_t immU = inst & 0xfffff000;
        int32_t immJ = ((int32_t)inst >> 31) << 20
                    | ((inst >> 21) & 0x3ff) << 1
                    | ((inst >> 20) & 0x1) << 11
                    | ((inst >> 12) & 0xff) << 12;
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
        case (0x63):
            switch (funct3)
            {
            case (0x0) : // beq rs1 rs2 imm branch equal
                if (reg[rs1] == reg[rs2]) next = pc + immB;
                break;
            case (0x1) : // bne rs1 rs2 imm branch not equal
                if (reg[rs1] != reg[rs2]) next = pc + immB;
                break;
            case (0x4) : // blt rs1 rs2 imm branch less than
                if ((int32_t)reg[rs1] < (int32_t)reg[rs2]) next = pc + immB;
                break;
            case (0x5) : // bge rs1 rs2 imm branch greater equal
                if ((int32_t)reg[rs1] >= (int32_t)reg[rs2]) next = pc + immB;
                break;
            case (0x6) : // bltu rs1 rs2 imm branch less than unsigned
                if (reg[rs1] < reg[rs2]) next = pc + immB;
                break;
            case (0x7) : // bgeu rs1 rs2 imm branch greater equal unsigned
                if (reg[rs1] >= reg[rs2]) next = pc + immB;
                break;
            default: cout << "ERROR 0x63\n";
                break;
            }
            break;
        case (0x37): // lui rd immU load upper immediate
            reg[rd] = immU;
            break;
        case (0x17): // AUIPC rd immU add upper immdiate to PC
            reg[rd] = pc + immU;
            break;
        case (0x6f): //jal rd imm jump and link
            next = pc + immJ;
            reg[rd] = pc + 4;
            break;
        case (0x67): //jalr rd rs1 imm jump and link register
            next = (reg[rs1] + imm) & ~1; // 명령어가 항상 짝수가 되게 조정
            reg[rd] = pc + 4;
            // rs1 과 rd가 같은 경우 순서가 꼬이지 않게 조정
            break;

        default: cout << "ERROR\n";
            break;
        
        }
        

        reg[0] = 0;                      
        pc = next;
        
    }
    for (int i = 1; i <= 16; i++) cout << "x" << i << " = " << (int32_t)reg[i] << "\n";
}
