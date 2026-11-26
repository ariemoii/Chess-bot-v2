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
        setBit(index, movementBoard);
      }
    }

    return movementBoard;
  }

  u64 Attacks::generateSlidingPieceAttackSquareBlocker(const Coord square, const u64 blockerBitboard, const std::vector<int> directions)
  {
    u64 attacks = 0ULL;

    const int start = square;

    for (int direction : directions)
    {
      int current = start;

      while (true)
      {
        int next = current + direction;

        // Make sure we didn't wrap around the board.
        int currentFile = current % 8;
        int nextFile = next % 8;

        if (next < 0 || next >= 64)
          break;

        // Horizontal movement must stay on the expected adjacent file.
        if (std::abs(nextFile - currentFile) > 1)
          break;

        u64 nextBit = 1ULL << next;

        attacks |= nextBit;

        // Stop after including the blocker (capture is possible).
        if (blockerBitboard & nextBit)
          break;

        current = next;
      }
    }

    return attacks;
  }
}