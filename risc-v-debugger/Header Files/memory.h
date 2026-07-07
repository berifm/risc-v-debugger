#pragma once

const int MEM_WORDS = 1024;
const int MEM_BYTES = MEM_WORDS * 4;

void resetMemory();

// Word access for lw / sw
int memRead(int wordAddr);
void memWrite(int wordAddr, int value);

// Byte / half-word access for - lb, lh, lbu, lhu, sb, sh
int memReadByte(int byteAddr);   // sign-extended
int memReadByteU(int byteAddr);  // zero-extended
int memReadHalf(int byteAddr);   // sign-extended
int memReadHalfU(int byteAddr);  // zero-extended
void memWriteByte(int byteAddr, int value);
void memWriteHalf(int byteAddr, int value);
 