#include "Helpers/FenUtil.h"
#include "Board/Board.h"
#include "Board/Move.h"
#include "Board/Coord.h"
#include "Attacks/Attacks.h"
#include "Board/Color.h"

#include <iostream>

using namespace Chess;

int main()
{
  Attacks::initialize();
  u64 blockerBitboard = 0ULL;
  setBit(Coord::b1, blockerBitboard);
  setBit(Coord::d6, blockerBitboard);
  setBit(Coord::a1, blockerBitboard);
  setBit(Coord::d3, blockerBitboard);
  printBitBoard(blockerBitboard);
  std::cout << "\n\n";
  printBitBoard(Attacks::rookAttacks[Coord::d1][Attacks::rookSquareToIndex(blockerBitboard, Coord::d1)]);
}