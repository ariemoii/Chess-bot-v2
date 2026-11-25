#include "Attacks/Attacks.h"
#include "Board/Coord.h"
#include "general.h"

#include <vector>

namespace Chess
{
  void Attacks::generateBishopMovementTable()
  {
    std::vector<int> directions = {-7, 7, -9, 9};
    for (int i = 0; i < 64; i++)
    {
      Attacks::bishopMovement[i] = generateSlidingPieceMovementSquare(static_cast<Coord>(i), directions);
    }
  };

  u64 Attacks::generateBishopAttackSquare(const Coord square)
  {
    return (bishopMovement[square] & ~BOARD_EDGES);
  }
}