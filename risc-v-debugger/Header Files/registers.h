#pragma once
#include <string>

// REGISTERS
extern int reg[32];

void resetRegisters();
void printRegisters();

// Converts ABI name (sp, ra, a0, t1 ...) to register number.
// Returns -1 if not found.
int abiToReg(const std::string& s);
 