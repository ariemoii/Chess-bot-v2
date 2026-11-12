#include "Attacks/Attacks.h"
#include "general.h"
#include "Board/Coord.h"
#include "Board/Piece.h"

#include <iostream>

namespace Chess
{

  u64 Attacks::pawnAttacks[2][64] = {};
  u64 Attacks::knightAttacks[64] = {};

  Attacks::Attacks()
  {
    generateKnightAttackTable();
  }

  Attacks::~Attacks() {};

}