#include "Attacks/Attacks.h"
#include "Board/Coord.h"

#include <vector>

namespace Chess
{
  void Attacks::generateRookMovementTable()
  {
    std::vector<int> directions = {-8, 8, -1, 1};
    for (int i = 0; i < 64; i++)
    {
      rookMovement[i] = generateSlidingPieceMovementSquare(static_cast<Coord>(i), directions);
    }
  };

  u64 Attacks::generateRookAttackSquare(const Coord square)
  {
    const u64 bit = 1ULL << square;

    const bool onAFile = bit & FILE_A;
    const bool onHFile = bit & FILE_H;
    const bool on1Rank = bit & RANK_1;
    const bool on8Rank = bit & RANK_8;

    u64 attackMask = rookMovement[square];

    // Horizontal ray
    if (onAFile || !onHFile)
      attackMask &= ~FILE_H;

    if (onHFile || !onAFile)
      attackMask &= ~FILE_A;

    // Vertical ray
    if (on1Rank || !on8Rank)
      attackMask &= ~RANK_8;

    if (on8Rank || !on1Rank)
      attackMask &= ~RANK_1;

    return attackMask;
  }
}