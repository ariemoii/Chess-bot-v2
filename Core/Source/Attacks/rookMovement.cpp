#include "Attacks/Attacks.h"
#include "general.h"
#include "Board/Coord.h"

#include <vector>

namespace Chess
{
  void Attacks::generateRookMovementTable()
  {
    std::vector<int> directions = {-8, +8, -1, +1};
    for (int i = 0; i < 64; i++)
    {
      Attacks::rookMovement[i] = generateSlidingPieceMovementSquare(static_cast<Coord>(i), directions);
    }
  };
}