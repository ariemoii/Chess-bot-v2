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

  PositionInfo p = parseFen("k7/3p4/8/4N3/8/3P4/8/K7 w - - 0 1");
  p.printInfo();

  std::cout << "\n\n";
  Board b;
  b.parsePosition(p);
  b.prettyPrint();
  MoveGenerator mg;
  MoveList moveList = mg.generateLegalMoves(b);
  printBitBoard(Attacks::knightMovement[Coord::e5]);
  std::cout << '\n';
  printBitBoard(Attacks::knightLegalMoves(Coord::e5));
  std::cout << moveList << std::endl;
}