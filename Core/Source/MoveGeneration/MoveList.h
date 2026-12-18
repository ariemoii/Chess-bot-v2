#ifndef MOVELIST_H_INCLUDED
#define MOVELIST_H_INCLUDED

#include "Board/Move.h"

#include <ostream>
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

    friend std::ostream &operator<<(std::ostream &out, MoveList &list)
    {
      out << "[\n";
      for (int i = 0; i < list.count; i++)
      {
        out << " " << list.moves[i] << '\n';
      }
      out << "]";
      return out;
    }

    Move &operator[](size_t idx)
    {
      return moves[idx];
    }
  };

}

#endif