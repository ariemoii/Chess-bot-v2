#ifndef GENERAL_H_INCLUDED
#define GENERAL_H_INCLUDED

#include <cstdint>
#include <iostream>
#include <string>

typedef uint64_t u64;

namespace Chess
{

  void printBitBoard(const u64 bitboard);

  void setBit(int square, u64 &bitboard);

  std::string intToSquare(int square);
}
#endif
