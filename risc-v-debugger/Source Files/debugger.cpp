#include "debugger.h"
#include "parser.h"
#include "executor.h"
#include "registers.h"
#include <iostream>
#include <stdexcept>

using namespace std;

void debug(const vector<string>& program) {
    int pc = 0;

    vector<int> breakpoints = { 3 };

    while (pc < (int)program.size()) {
        cout << "\n[PC=" << pc << "] " << program[pc] << endl;

        for (int bp : breakpoints) {
            if (pc == bp)
                cout << "*** BREAKPOINT ***\n";
        }

        try {
            Instruction inst = parse(program[pc]);
            pc = execute(inst, pc);
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
            pc++;
        }

        printRegisters();

        cout << "Press ENTER...";
        cin.get();
    }
} 
