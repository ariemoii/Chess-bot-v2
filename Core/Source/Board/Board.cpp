#include "Board/Board.h"

#include <iostream>

Chess::Board::Board() {}
Chess::Board::~Board() {}

void Chess::Board::printBitBoard(Piece piece) const
{
  u64 bitboard = bitboards[piece];
  for (int i = 0; i < 8; i++)
  {
    for (int j = 0; j < 8; j++)
    {
      std::cout << (bitboard & (1ULL << (j * 8 + i)) ? "1" : "0");
    }
    std::cout << '\n';
  }
}