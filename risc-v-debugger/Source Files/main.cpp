#include "registers.h"
#include "memory.h"
#include "debugger.h"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    cout << "\n=== RISC-V Mini Debugger (User Input) ===\n";
    cout << "Supported commands: add sub xor or and sll srl sra slt sltu\n";
    cout << "                      addi xori ori andi slli srli srai slti sltiu\n";
    cout << "                      lb lh lw lbu lhu sb sh sw\n";
    cout << "                      beq bne blt bge bltu bgeu jal jalr lui auipc\n";
    cout << "                      ecall ebreak\n";

    vector<string> program;
    string line;

    cout << "Enter commands (type 'done' to finish):\n";

    while (true) {
        cout << "> ";
        getline(cin, line);

        if (line == "done")
            break;

        if (!line.empty())
            program.push_back(line);
    }

    if (program.empty()) {
        cout << "Program is empty!\n";
        return 0;
    }

    resetRegisters();
    resetMemory();
    debug(program);

    return 0;
} 
