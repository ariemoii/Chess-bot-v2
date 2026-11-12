#include "Attacks/Attacks.h"
#include "Board/Coord.h"
#include "general.h"

#include <iostream>

namespace Chess
{

  u64 Attacks::generateKnightAttacksSquare(const Coord square)
  {
    u64 pieceBoard = (1ULL << square);
    u64 attackBoard = 0;

    attackBoard |= (pieceBoard >> 15) & ~Attacks::FILE_A;
    attackBoard |= (pieceBoard >> 17) & ~Attacks::FILE_H;

    attackBoard |= (pieceBoard >> 6) & ~(Attacks::FILE_A | Attacks::FILE_B);
    attackBoard |= (pieceBoard >> 10) & ~(Attacks::FILE_G | Attacks::FILE_H);

    attackBoard |= (pieceBoard << 10) & ~(Attacks::FILE_A | Attacks::FILE_B);
    attackBoard |= (pieceBoard << 6) & ~(Attacks::FILE_G | Attacks::FILE_H);

    attackBoard |= (pieceBoard << 17) & ~Attacks::FILE_A;
    attackBoard |= (pieceBoard << 15) & ~Attacks::FILE_H;

    return attackBoard;
  }

  void Attacks::generateKnightAttackTable()
  {
    for (int i = Coord::a1; i <= Coord::h8; i++)
    {
      Attacks::knightAttacks[i] = generateKnightAttacksSquare(static_cast<Coord>(i));
    }
  }

}
