#include "executor.h"
#include "registers.h"
#include "memory.h"
#include <iostream>

using namespace std;

int execute(const Instruction& inst, int pc) {
    // R-type
    if (inst.op == "add") {
        reg[inst.rd] = reg[inst.rs1] + reg[inst.rs2];
    }
    else if (inst.op == "sub") {
        reg[inst.rd] = reg[inst.rs1] - reg[inst.rs2];
    }
    else if (inst.op == "xor") {
        reg[inst.rd] = reg[inst.rs1] ^ reg[inst.rs2];
    }
    else if (inst.op == "or") {
        reg[inst.rd] = reg[inst.rs1] | reg[inst.rs2];
    }
    else if (inst.op == "and") {
        reg[inst.rd] = reg[inst.rs1] & reg[inst.rs2];
    }
    else if (inst.op == "sll") {
        reg[inst.rd] = reg[inst.rs1] << (reg[inst.rs2] & 0x1F);
    }
    else if (inst.op == "srl") {
        reg[inst.rd] = (int)((unsigned int)reg[inst.rs1] >> (reg[inst.rs2] & 0x1F));
    }
    else if (inst.op == "sra") {
        reg[inst.rd] = reg[inst.rs1] >> (reg[inst.rs2] & 0x1F); // msb-extends
    }
    else if (inst.op == "slt") {
        reg[inst.rd] = (reg[inst.rs1] < reg[inst.rs2]) ? 1 : 0;
    }
    else if (inst.op == "sltu") {
        reg[inst.rd] = ((unsigned int)reg[inst.rs1] < (unsigned int)reg[inst.rs2]) ? 1 : 0;
    }

    // I-type (arithmetic/logic)
    else if (inst.op == "addi") {
        reg[inst.rd] = reg[inst.rs1] + inst.imm;
    }
    else if (inst.op == "xori") {
        reg[inst.rd] = reg[inst.rs1] ^ inst.imm;
    }
    else if (inst.op == "ori") {
        reg[inst.rd] = reg[inst.rs1] | inst.imm;
    }
    else if (inst.op == "andi") {
        reg[inst.rd] = reg[inst.rs1] & inst.imm;
    }
    else if (inst.op == "slli") {
        reg[inst.rd] = reg[inst.rs1] << (inst.imm & 0x1F);
    }
    else if (inst.op == "srli") {
        reg[inst.rd] = (int)((unsigned int)reg[inst.rs1] >> (inst.imm & 0x1F));
    }
    else if (inst.op == "srai") {
        reg[inst.rd] = reg[inst.rs1] >> (inst.imm & 0x1F);
    }
    else if (inst.op == "slti") {
        reg[inst.rd] = (reg[inst.rs1] < inst.imm) ? 1 : 0;
    }
    else if (inst.op == "sltiu") {
        reg[inst.rd] = ((unsigned int)reg[inst.rs1] < (unsigned int)inst.imm) ? 1 : 0;
    }

    // Load
    else if (inst.op == "lb") {
        reg[inst.rd] = memReadByte(reg[inst.rs1] + inst.imm);
    }
    else if (inst.op == "lbu") {
        reg[inst.rd] = memReadByteU(reg[inst.rs1] + inst.imm);
    }
    else if (inst.op == "lh") {
        reg[inst.rd] = memReadHalf(reg[inst.rs1] + inst.imm);
    }
    else if (inst.op == "lhu") {
        reg[inst.rd] = memReadHalfU(reg[inst.rs1] + inst.imm);
    }
    else if (inst.op == "lw") {
        int addr = (reg[inst.rs1] + inst.imm) / 4;
        reg[inst.rd] = memRead(addr);
    }

    // Store
    else if (inst.op == "sb") {
        memWriteByte(reg[inst.rs1] + inst.imm, reg[inst.rs2]);
    }
    else if (inst.op == "sh") {
        memWriteHalf(reg[inst.rs1] + inst.imm, reg[inst.rs2]);
    }
    else if (inst.op == "sw") {
        int addr = (reg[inst.rs1] + inst.imm) / 4;
        memWrite(addr, reg[inst.rs2]);
    }

    // Branch
    else if (inst.op == "beq") {
        if (reg[inst.rs1] == reg[inst.rs2]) return pc + inst.imm;
    }
    else if (inst.op == "bne") {
        if (reg[inst.rs1] != reg[inst.rs2]) return pc + inst.imm;
    }
    else if (inst.op == "blt") {
        if (reg[inst.rs1] < reg[inst.rs2]) return pc + inst.imm;
    }
    else if (inst.op == "bge") {
        if (reg[inst.rs1] >= reg[inst.rs2]) return pc + inst.imm;
    }
    else if (inst.op == "bltu") {
        if ((unsigned int)reg[inst.rs1] < (unsigned int)reg[inst.rs2]) return pc + inst.imm;
    }
    else if (inst.op == "bgeu") {
        if ((unsigned int)reg[inst.rs1] >= (unsigned int)reg[inst.rs2]) return pc + inst.imm;
    }

    // Jump
    else if (inst.op == "jal") {
        reg[inst.rd] = pc + 1;
        return pc + inst.imm;
    }
    else if (inst.op == "jalr") {
        int target = reg[inst.rs1] + inst.imm;
        reg[inst.rd] = pc + 1;
        return target;
    }

    // U-type
    else if (inst.op == "lui") {
        reg[inst.rd] = inst.imm << 12;
    }
    else if (inst.op == "auipc") {
        reg[inst.rd] = pc + (inst.imm << 12); // NOTE: In this simulator, PC is the instruction index, not the actual byte address.

    // System
    else if (inst.op == "ecall") {
        cout << "[ECALL] Control transferred to the system (OS transfer is not simulated)\n";
    }
    else if (inst.op == "ebreak") {
        cout << "[EBREAK] Control transferred to the debugger\n";
    }

    reg[0] = 0;
    return pc + 1;
} 
