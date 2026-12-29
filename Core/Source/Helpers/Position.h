#ifndef POSITION_H_INCLUDED
#define POSITION_H_INCLUDED

#include <array>
#include "Board/Coord.h"
#include "Board/Piece.h"

namespace Chess
{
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
}
#endif