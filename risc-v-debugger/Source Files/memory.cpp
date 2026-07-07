#include "memory.h"
#include <iostream>
#include <cstdint>

using namespace std;

// byte-adreslenebilir bellek
static unsigned char memBytes[MEM_BYTES] = { 0 };

void resetMemory() {
    for (int i = 0; i < MEM_BYTES; i++) memBytes[i] = 0;
}

int memRead(int wordAddr) {
    if (wordAddr < 0 || wordAddr >= MEM_WORDS) {
        cout << "Memory read error\n";
        return 0;
    }
    int base = wordAddr * 4;
    return (memBytes[base]) | (memBytes[base + 1] << 8) |
           (memBytes[base + 2] << 16) | (memBytes[base + 3] << 24);
}

void memWrite(int wordAddr, int value) {
    if (wordAddr < 0 || wordAddr >= MEM_WORDS) {
        cout << "Memory write error\n";
        return;
    }
    int base = wordAddr * 4;
    memBytes[base]     = value & 0xFF;
    memBytes[base + 1] = (value >> 8) & 0xFF;
    memBytes[base + 2] = (value >> 16) & 0xFF;
    memBytes[base + 3] = (value >> 24) & 0xFF;
}

int memReadByte(int byteAddr) {
    if (byteAddr < 0 || byteAddr >= MEM_BYTES) { cout << "Memory read error\n"; return 0; }
    return (int8_t)memBytes[byteAddr];
}
int memReadByteU(int byteAddr) {
    if (byteAddr < 0 || byteAddr >= MEM_BYTES) { cout << "Memory read error\n"; return 0; }
    return (int)memBytes[byteAddr];
}
int memReadHalf(int byteAddr) {
    if (byteAddr < 0 || byteAddr + 1 >= MEM_BYTES) { cout << "Memory read error\n"; return 0; }
    int16_t val = (int16_t)(memBytes[byteAddr] | (memBytes[byteAddr + 1] << 8));
    return val;
}
int memReadHalfU(int byteAddr) {
    if (byteAddr < 0 || byteAddr + 1 >= MEM_BYTES) { cout << "Memory read error\n"; return 0; }
    return (memBytes[byteAddr] | (memBytes[byteAddr + 1] << 8)) & 0xFFFF;
}
void memWriteByte(int byteAddr, int value) {
    if (byteAddr < 0 || byteAddr >= MEM_BYTES) { cout << "Memory write error\n"; return; }
    memBytes[byteAddr] = value & 0xFF;
}
void memWriteHalf(int byteAddr, int value) {
    if (byteAddr < 0 || byteAddr + 1 >= MEM_BYTES) { cout << "Memory write error\n"; return; }
    memBytes[byteAddr]     = value & 0xFF;
    memBytes[byteAddr + 1] = (value >> 8) & 0xFF;
} 
