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

  for (int i = 0; i < 64; i++)
  {
    printBitBoard(Attacks::generateQueenAttackSquare(static_cast<Coord>(i)));
    std::cout << "square = " << static_cast<Coord>(i);
    std::cout << '\n';
  }
}