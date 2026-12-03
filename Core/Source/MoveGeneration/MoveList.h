#ifndef MOVELIST_H_INCLUDED
#define MOVELIST_H_INCLUDED

#include "Board/Move.h"

#include <array>

namespace Chess
{

  struct MoveList
  {
    std::array<Move, 256> moves;
    int count = 0;

    void add(Move move)
    {
      moves[count++] = move;
    }
  };

}

#endif