#include "Attacks/Attacks.h"
#include "Board/Coord.h"

#include <vector>

namespace Chess
{
  void Attacks::generateQueenMovementTable()
  {
    std::vector<int> directions = {-7, 7, -9, 9, -8, 8, -1, 1};
    for (int i = 0; i < 64; i++)
    {
      Attacks::queenMovement[i] = generateSlidingPieceMovementSquare(static_cast<Coord>(i), directions);
    }
  };

  u64 Attacks::generateQueenAttackSquare(const Coord square)
  {
    return generateBishopAttackSquare(square) | generateRookAttackSquare(square);
  }
}