#include "Helpers/FenUtil.h"
#include "Board/Board.h"
#include "Board/Move.h"
#include "Board/Coord.h"
#include "Attacks/Attacks.h"

#include <iostream>

using namespace Chess;

int main()
{
  PositionInfo p;
  p = parseFen();
  std::cout << '\n';
  Board b;
  b.parsePosition(p);
  b.prettyPrint();

  Move move = {Coord::a1, Coord::a5};
  b.makeMove(move);
  b.prettyPrint();
  Attacks::initialize();
  b.printBitBoard(Attacks::bishopMovement[Coord::a8]);
}