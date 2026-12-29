#ifndef FENUTIL_H_INCLUDED
#define FENUTIL_H_INCLUDED

#include "Board/Piece.h"
#include "Board/Coord.h"
#include "Helpers/Position.h"

#include <string_view>
#include <array>

namespace Chess
{

  constexpr std::string_view getStartFen() { return "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"; }

  PositionInfo parseFen(const std::string_view fen = getStartFen());
  std::string makeFenFromPos(PositionInfo &pos);
}

#endif