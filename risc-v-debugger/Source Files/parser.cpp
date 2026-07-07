#include "parser.h"
#include "registers.h"
#include <sstream>
#include <stdexcept>
#include <set>

using namespace std;

static string stripComma(string s) {
    if (!s.empty() && s.back() == ',') s.pop_back();
    return s;
}

static int parseReg(const string& s) {
    if (s.size() >= 2 && s[0] == 'x') {
        try {
            int r = stoi(s.substr(1));
            if (r >= 0 && r < 32) return r;
        } catch (...) {}
    }
    int abi = abiToReg(s);
    if (abi != -1) return abi;
    throw runtime_error("Invalid register: " + s);
}

static void parseOffset(const string& token, int& imm, int& rs1) {
    auto p1 = token.find('(');
    auto p2 = token.find(')');

    if (p1 == string::npos || p2 == string::npos)
        throw runtime_error("Invalid memory format");

    imm = stoi(token.substr(0, p1));
    rs1 = parseReg(token.substr(p1 + 1, p2 - p1 - 1));
}

// Komut kategorileri (RISC-V Instruction Set tablosuna gore)
static bool isRType(const string& op) {
    static const set<string> ops = { "add", "sub", "xor", "or", "and",
                                      "sll", "srl", "sra", "slt", "sltu" };
    return ops.count(op) > 0;
}
static bool isIType(const string& op) {
    static const set<string> ops = { "addi", "xori", "ori", "andi",
                                      "slli", "srli", "srai", "slti", "sltiu" };
    return ops.count(op) > 0;
}
static bool isLoad(const string& op) {
    static const set<string> ops = { "lb", "lh", "lw", "lbu", "lhu" };
    return ops.count(op) > 0;
}
static bool isStore(const string& op) {
    static const set<string> ops = { "sb", "sh", "sw" };
    return ops.count(op) > 0;
}
static bool isBranch(const string& op) {
    static const set<string> ops = { "beq", "bne", "blt", "bge", "bltu", "bgeu" };
    return ops.count(op) > 0;
}

Instruction parse(const string& line) {
    Instruction inst{};
    istringstream ss(line);
    ss >> inst.op;

    if (isRType(inst.op)) {
        string rd, rs1, rs2;
        ss >> rd >> rs1 >> rs2;
        inst.rd = parseReg(stripComma(rd));
        inst.rs1 = parseReg(stripComma(rs1));
        inst.rs2 = parseReg(stripComma(rs2));
    }
    else if (isIType(inst.op)) {
        string rd, rs1, imm;
        ss >> rd >> rs1 >> imm;
        inst.rd = parseReg(stripComma(rd));
        inst.rs1 = parseReg(stripComma(rs1));
        inst.imm = stoi(stripComma(imm));
    }
    else if (isLoad(inst.op)) {
        string rd, addr;
        ss >> rd >> addr;
        inst.rd = parseReg(stripComma(rd));
        parseOffset(addr, inst.imm, inst.rs1);
    }
    else if (isStore(inst.op)) {
        string rs2, addr;
        ss >> rs2 >> addr;
        inst.rs2 = parseReg(stripComma(rs2));
        parseOffset(addr, inst.imm, inst.rs1);
    }
    else if (isBranch(inst.op)) {
        string rs1, rs2, imm;
        ss >> rs1 >> rs2 >> imm;
        inst.rs1 = parseReg(stripComma(rs1));
        inst.rs2 = parseReg(stripComma(rs2));
        inst.imm = stoi(imm);
    }
    else if (inst.op == "jal") {
        string rd, imm;
        ss >> rd >> imm;
        inst.rd = parseReg(stripComma(rd));
        inst.imm = stoi(stripComma(imm));
    }
    else if (inst.op == "jalr") {
        string rd, addr;
        ss >> rd >> addr;
        inst.rd = parseReg(stripComma(rd));
        parseOffset(addr, inst.imm, inst.rs1);
    }
    else if (inst.op == "lui" || inst.op == "auipc") {
        string rd, imm;
        ss >> rd >> imm;
        inst.rd = parseReg(stripComma(rd));
        inst.imm = stoi(stripComma(imm));
    }
    else if (inst.op == "ecall" || inst.op == "ebreak") {
        // operandsiz
    }
    else {
        throw runtime_error("Unknown instruction");
    }

    return inst;
} 
