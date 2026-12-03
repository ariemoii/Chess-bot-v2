#ifndef MOVEGENERATOR_H_INCLUDED
#define MOVEGENERATOR_H_INCLUDED

#include "Board/Board.h"
#include "Board/Move.h"
#include "Attacks/Attacks.h"
#include "Board/Coord.h"
#include "MoveGeneration/MoveList.h"

#include <vector>

namespace Chess
{
  class MoveGenerator
  {

  private:
    void generateLegalKnightMoves(const Board &board, MoveList &moveList) const;

  public:
    MoveGenerator() { Attacks::initialize(); }
    MoveList generateLegalMoves(const Board &board) const;
  };
}

#endif