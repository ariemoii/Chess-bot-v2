#include "Helpers/FenUtil.h"
#include "Board/Board.h"
#include "Board/Move.h"
#include "Board/Coord.h"
#include "Attacks/Attacks.h"

#include <iostream>

using namespace Chess;

int main()
{
  Attacks::initialize();
  Board::printBitBoard(Attacks::kingMovement[Coord::a8]);
}