#include "general.h"

namespace Chess
{

  void printBitBoard(const u64 bitboard)
  {
    for (int rank = 7; rank >= 0; --rank)
    {
      for (int file = 0; file < 8; ++file)
      {
        int square = rank * 8 + file;
        std::cout << ((bitboard & (1ULL << square)) ? "1 " : "0 ");
      }
      std::cout << '\n';
    }

    std::cout << "a b c d e f g h\n";
  }

  void setBit(int square, u64 &bitboard)
  {
    if (square >= 64)
    {
      return;
    }
    bitboard |= (1ULL << square);
  }

  std::string intToSquare(int square)
  {
    char file, rank;
    rank = square / 8 + '1';
    file = square % 8 + 'a';
    std::string returning;
    returning.push_back(file);
    returning.push_back(rank);
    return returning;
  }

}