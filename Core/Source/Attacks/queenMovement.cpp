#include "Attacks/Attacks.h"
#include "Board/Coord.h"

#include <vector>

namespace Chess
{
  void Attacks::initQueenAttacks()
  {
    std::vector<int> directions = {-7, 7, -9, 9, -8, 8, -1, 1};
    for (int square = 0; square < 64; square++)
    {
      Attacks::queenMovement[square] = generateSlidingPieceMovementSquare(static_cast<Coord>(square), directions);
    }
  };

  u64 Attacks::generateQueenAttackSquare(const Coord square)
  {
    return generateBishopAttackSquare(square) | generateRookAttackSquare(square);
  }

  u64 Attacks::queenLegalMoves(const u64 blockerBitboard, const Coord square)
  {
    u64 rookLegalMovesBitboard = rookAttacks[square][((blockerBitboard & rookMasks[square]) * rookMagics[square]) >> rookShifts[square]];
    u64 bishopLegalMovesBitboard = bishopAttacks[square][((blockerBitboard & bishopMasks[square]) * bishopMagics[square]) >> bishopShifts[square]];

    return rookLegalMovesBitboard | bishopLegalMovesBitboard;
  }
}