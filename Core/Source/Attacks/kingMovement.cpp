#include "Attacks/Attacks.h"
#include "Board/Coord.h"
#include "general.h"

#include "Board/Board.h"

#include <iostream>

namespace Chess
{

  void Attacks::generateKingMovementTable()
  {
    for (int i = Coord::a1; i <= Coord::h8; i++)
    {
      Attacks::kingMovement[i] = generateKingMovementSquare(static_cast<Coord>(i));
    }
  }

  u64 Attacks::generateKingMovementSquare(const Coord square)
  {
    u64 pieceBoard = 0;
    u64 movementBoard = 0;

    setBit(square, pieceBoard);

    movementBoard |= (pieceBoard >> 1) & ~Attacks::FILE_H;
    movementBoard |= (pieceBoard << 1) & ~Attacks::FILE_A;

    movementBoard |= (pieceBoard >> 8);
    movementBoard |= (pieceBoard << 8);

    movementBoard |= (pieceBoard >> 7) & ~Attacks::FILE_A;
    movementBoard |= (pieceBoard << 7) & ~Attacks::FILE_H;

    movementBoard |= (pieceBoard >> 9) & ~Attacks::FILE_H;
    movementBoard |= (pieceBoard << 9) & ~Attacks::FILE_A;

    return movementBoard;
  }

}
