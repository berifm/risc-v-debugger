#pragma once
#include "instruction.h"

// Executes the instruction and returns the next PC value.
int execute(const Instruction& inst, int pc);
 