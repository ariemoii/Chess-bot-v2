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
  PositionInfo p = parseFen();
  p.printInfo();
  Board b;
  b.parsePosition(p);
  b.prettyPrint();
}