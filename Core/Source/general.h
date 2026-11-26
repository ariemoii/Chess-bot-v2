#ifndef GENERAL_H_INCLUDED
#define GENERAL_H_INCLUDED

#include <cstdint>
#include <iostream>

typedef uint64_t u64;

namespace Chess
{

  void printBitBoard(const u64 bitboard);

  void setBit(int square, u64 &bitboard);

}
#endif
