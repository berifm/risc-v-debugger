#pragma once
#include <string>

// STRUCT
struct Instruction {
    std::string op;
    int rd = 0, rs1 = 0, rs2 = 0;
    int imm = 0;
}; 
