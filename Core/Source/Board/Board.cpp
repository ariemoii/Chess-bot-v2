#include "Board/Board.h"

#include <iostream>

Chess::Board::Board() {}
Chess::Board::~Board() {}

void Chess::Board::printBitBoard(const Piece piece) const
{
  const u64 bitboard = bitboards[piece];
  for (int i = 0; i < 8; i++)
  {
    for (int j = 0; j < 8; j++)
    {
      std::cout << (bitboard & (1ULL << (j * 8 + i)) ? "1" : "0");
    }
    std::cout << '\n';
  }
}

void Chess::Board::prettyPrint() const
{
  constexpr char pieceToChar[Chess::Piece::NUM_PIECE] = {
      'N', 'R', 'B', 'K', 'Q', 'P',
      'n', 'r', 'b', 'k', 'q', 'p'};

  for (int i = 7; i >= 0; --i)
  {
    std::cout << i + 1 << " ";

    for (int j = 0; j < 8; ++j)
    {
      int idx = 8 * i + j;
      u64 mask = 1ULL << idx;

      bool foundPiece = false;

      for (int k = 0; k < Chess::Piece::NUM_PIECE; ++k)
      {
        if (bitboards[k] & mask)
        {
          std::cout << pieceToChar[k] << ' ';
          foundPiece = true;
          break;
        }
      }

      if (!foundPiece)
        std::cout << ". ";
    }

    std::cout << '\n';
  }

  std::cout << "  a b c d e f g h\n";
}