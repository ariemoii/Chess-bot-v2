#include "Attacks/Attacks.h"
#include "Board/Coord.h"
#include "general.h"

namespace Chess
{

  void Attacks::initKnightAttacks()
  {
    for (int i = Coord::a1; i <= Coord::h8; i++)
    {
      Attacks::knightMovement[i] = generateKnightMovementSquare(static_cast<Coord>(i));
    }
  }

  u64 Attacks::generateKnightMovementSquare(const Coord square)
  {
    u64 pieceBoard = 0;
    u64 movementBoard = 0;

    setBit(square, pieceBoard);

    movementBoard |= (pieceBoard >> 15) & ~Attacks::FILE_A;
    movementBoard |= (pieceBoard >> 17) & ~Attacks::FILE_H;

    movementBoard |= (pieceBoard >> 6) & ~(Attacks::FILE_A | Attacks::FILE_B);
    movementBoard |= (pieceBoard >> 10) & ~(Attacks::FILE_G | Attacks::FILE_H);

    movementBoard |= (pieceBoard << 10) & ~(Attacks::FILE_A | Attacks::FILE_B);
    movementBoard |= (pieceBoard << 6) & ~(Attacks::FILE_G | Attacks::FILE_H);

    movementBoard |= (pieceBoard << 17) & ~Attacks::FILE_A;
    movementBoard |= (pieceBoard << 15) & ~Attacks::FILE_H;

    return movementBoard;
  }

  u64 Attacks::knightLegalMoves(const Coord square)
  {
    return knightMovement[square];
  }

}
