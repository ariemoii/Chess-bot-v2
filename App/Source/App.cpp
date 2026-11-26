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
  setBit(Coord::b4, blockerBitboard);
  setBit(Coord::d6, blockerBitboard);
  setBit(Coord::h4, blockerBitboard);
  setBit(Coord::d3, blockerBitboard);
  std::cout << "blockerbitboard = \n";
  printBitBoard(blockerBitboard);
  putchar('\n');
  printBitBoard(Attacks::generateSlidingPieceAttackSquareBlocker(Coord::d4, blockerBitboard, {8, -8, -1, 1}));
}