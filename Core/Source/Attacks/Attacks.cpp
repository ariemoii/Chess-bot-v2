#include "Attacks/Attacks.h"
#include "general.h"

namespace Chess
{

  u64 Attacks::pawnAttack[2][64] = {};
  u64 Attacks::knightMovement[64] = {};
  u64 Attacks::rookMovement[64] = {};
  u64 Attacks::bishopMovement[64] = {};
  u64 Attacks::queenMovement[64] = {};
  u64 Attacks::kingMovement[64] = {};

  Attacks::Attacks() {};
  Attacks::~Attacks() {};

  void Attacks::initialize()
  {
    generateKnightMovementTable();
    generateRookMovementTable();
    generateBishopMovementTable();
    generateQueenMovementTable();
    generateKingMovementTable();
    generatePawnAttackTable();
  }

}