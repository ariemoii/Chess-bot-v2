#include "Attacks/Attacks.h"
#include "Board/Coord.h"
#include "general.h"

#include <vector>
#include <bit>

namespace Chess
{
  void Attacks::initRookAttacks()
  {
    std::vector<int> directions = {-8, 8, -1, 1};
    for (int i = 0; i < 64; i++)
    {
      rookMovement[i] = generateSlidingPieceMovementSquare(static_cast<Coord>(i), directions);
      rookMasks[i] = generateRookAttackSquare(static_cast<Coord>(i));
      rookShifts[i] = 64 - std::popcount(rookMasks[i]);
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

  u64 Attacks::generateRookAttackSquareBlocker(const Coord square, const u64 blockerBitboard)
  {
    return generateSlidingPieceAttackSquareBlocker(square, blockerBitboard, {8, -8, 1, -1});
  }
}