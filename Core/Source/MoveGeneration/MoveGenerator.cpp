#include "MoveGeneration/MoveGenerator.h"
#include "MoveGeneration/MoveList.h"
#include "Attacks/Attacks.h"

#include "general.h"

namespace Chess
{
  MoveList MoveGenerator::generateLegalMoves(const Board &board) const
  {
    MoveList moveList;
    generateLegalKnightMoves(board, moveList);

    return moveList;
  }

  void MoveGenerator::generateLegalKnightMoves(const Board &board, MoveList &moveList) const
  {
    u64 knights = (board.sideToMove == Color::WHITE) ? board.getPieceBitboard(WHITE_KNIGHT) : board.getPieceBitboard(BLACK_KNIGHT);
    while (knights)
    {
      Coord from = static_cast<Coord>(popLSB(knights));
      std::cout << "fromdsquare = " << from << std::endl;
      u64 knightAttack = Attacks::knightLegalMoves(from) & ~board.getColorBitboard(board.sideToMove);
      printBitBoard(board.getColorBitboard(Color::WHITE));
      while (knightAttack)
      {
        Coord to = static_cast<Coord>(popLSB(knightAttack));
        moveList.add(Move(from, to));
      }
    }
  }

}