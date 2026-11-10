#ifndef MOVE_H_INCLUDED
#define MOVE_H_INCLUDED

#include "Board/Coord.h"

namespace Chess
{

  struct Move
  {
    Coord fromSquare;
    Coord toSquare;
  };

}

#endif