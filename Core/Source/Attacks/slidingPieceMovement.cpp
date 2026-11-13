#include "Attacks/Attacks.h"
#include "general.h"
#include "Board/Coord.h"

#include <vector>

namespace Chess
{
  u64 Attacks::generateSlidingPieceMovementSquare(const Coord square, const std::vector<int> directions)
  {
    u64 movementBoard = 0;

    for (const int dir : directions)
    {
      int rank = square / 8;
      int file = square % 8;

      // Convert direction into file/rank movement.
      int df = 0;
      int dr = 0;

      switch (dir)
      {
      case 1:
        df = 1;
        break;
      case -1:
        df = -1;
        break;
      case 8:
        dr = 1;
        break;
      case -8:
        dr = -1;
        break;
      case 9:
        df = 1;
        dr = 1;
        break;
      case -9:
        df = -1;
        dr = -1;
        break;
      case 7:
        df = -1;
        dr = 1;
        break;
      case -7:
        df = 1;
        dr = -1;
        break;
      }

      while (true)
      {
        file += df;
        rank += dr;

        if (file < 0 || file >= 8 || rank < 0 || rank >= 8)
          break;

        const int index = rank * 8 + file;
        movementBoard |= (1ULL << index);
      }
    }

    return movementBoard;
  }
}