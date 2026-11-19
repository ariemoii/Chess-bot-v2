#ifndef FENUTIL_H_INCLUDED
#define FENUTIL_H_INCLUDED

#include "Board/Piece.h"
#include "Board/Coord.h"

#include <string_view>
#include <array>

namespace Chess
{

  constexpr std::string_view getStartFen() { return "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"; }

  struct PositionInfo
  {
    std::array<Chess::Piece, 64> squares;
    bool isWhiteToMove = true;
    bool whiteCastleQueenSide = false;
    bool whiteCastleKingSide = false;
    bool blackCastleKingSide = false;
    bool blackCastleQueenSide = false;

    Coord enPassantSquare = Coord::NO_SQUARE;

    int halfMovesSincePawnPushOrPieceCapture = 0;
    int fullMoveClock = 0;

    PositionInfo()
    {
      squares.fill(Piece::PIECE_NONE);
    }

    void printInfo();
  };

  PositionInfo parseFen(const std::string_view fen = getStartFen());
}

#endif