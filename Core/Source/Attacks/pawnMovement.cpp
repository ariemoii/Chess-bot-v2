#include "Attacks/Attacks.h"
#include "Board/Coord.h"
#include "Board/Color.h"
#include "general.h"

namespace Chess
{
  void Attacks::generatePawnAttackTable()
  {
    for (int i = Coord::a1; i <= Coord::h8; i++)
    {
      pawnAttack[Color::WHITE][i] = generatePawnAttackSquare(static_cast<Coord>(i), Color::WHITE);
      pawnAttack[Color::BLACK][i] = generatePawnAttackSquare(static_cast<Coord>(i), Color::BLACK);
    }
  }

  u64 Attacks::generatePawnAttackSquare(const Coord square, const Color color)
  {
    u64 attackBoard = 0;
    if (color == Color::WHITE)
    {
      attackBoard |= generateWhitePawnAttackSquare(square);
    }
    if (color == Color::BLACK)
    {
      attackBoard |= generateBlackPawnAttackSquare(square);
    }

    return attackBoard;
  }

  u64 Attacks::generateWhitePawnAttackSquare(const Coord square)
  {
    u64 attackBitboard = 0;
    u64 pieceBitBoard = 0;
    setBit(square, pieceBitBoard);

    attackBitboard |= ((pieceBitBoard << 7) & ~Attacks::FILE_H);
    attackBitboard |= ((pieceBitBoard << 9) & ~Attacks::FILE_A);

    return attackBitboard;
  }

  u64 Attacks::generateBlackPawnAttackSquare(const Coord square)
  {
    u64 attackBitboard = 0;
    u64 pieceBitBoard = 0;
    setBit(square, pieceBitBoard);

    attackBitboard |= ((pieceBitBoard >> 7) & ~Attacks::FILE_A);
    attackBitboard |= ((pieceBitBoard >> 9) & ~Attacks::FILE_H);
    return attackBitboard;
  }
}