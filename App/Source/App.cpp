#include "Helpers/FenUtil.h"
#include "Board/Board.h"
#include "Board/Move.h"
#include "Board/Coord.h"
#include "Attacks/Attacks.h"
#include "Board/Color.h"
#include "MoveGeneration/MoveGenerator.h"
#include "MoveGeneration/MoveList.h"

#include <iostream>

using namespace Chess;

int main()
{
  Attacks::initialize();

  PositionInfo p = parseFen("k7/6p1/1P6/2p5/ppPQ2PP/8/1P3P2/K7 w - - 0 1");
  p.printInfo();

  std::cout << "\n\n";
  Board b;
  b.parsePosition(p);
  b.prettyPrint();
  MoveGenerator mg;
  MoveList moveList = mg.generateLegalMoves(b);
  std::cout << moveList << std::endl;
}