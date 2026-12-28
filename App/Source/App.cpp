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

  PositionInfo p = parseFen("rnbqkbnr/p1pppppp/8/1p6/8/N7/PPPPPPPP/R1BQKBNR w KQkq - 0 1");
  p.printInfo();

  std::cout << "\n\n";
  Board b;
  b.parsePosition(p);
  b.prettyPrint();
  MoveGenerator mg;
  MoveList moveList;
  mg.generateLegalMoves(b, moveList);

  b.prettyPrint();

  // std::cout << moveList[2] << std::endl;

  // b.makeMove(moveList[2]);
  // b.prettyPrint();
  // b.unmakeLastMove();
  // b.prettyPrint();

  printBitBoard(Attacks::pawnAttack[Color::BLACK][Coord::b4]);

  std::cout << "Num moves = " << moveList.count << std::endl;
}