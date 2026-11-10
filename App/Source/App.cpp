#include "Helpers/FenUtil.h"
#include "Board/Board.h"

#include <iostream>

int main()
{
  Chess::PositionInfo p;
  p = Chess::parseFen();
  p.printInfo();
  std::cout << '\n';
  Chess::Board b;
  b.parsePosition(p);
  b.prettyPrint();
}