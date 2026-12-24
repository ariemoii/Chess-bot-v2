#include "Board/Board.h"
#include "Board/Move.h"
#include "Board/Piece.h"

#include <iostream>
#include <bitset>

namespace Chess
{
  // handle caslting rights, en passant, everything in between.
  void Board::makeMove(const Move move)
  {
    const Piece pieceOnFromSquare = pieceOnSquare[move.getStartSquare()];
    const Piece pieceOnToSquare = pieceOnSquare[move.getToSquare()];
    addPiece(pieceOnFromSquare, move.getToSquare());
    removePiece(pieceOnToSquare, move.getToSquare());
    removePiece(pieceOnFromSquare, move.getStartSquare());
    pieceOnSquare[move.getStartSquare()] = Piece::PIECE_NONE;
    pieceOnSquare[move.getToSquare()] = pieceOnFromSquare;

    allGameStates[currentPly].setCapturedPiece(pieceOnToSquare);
    allGameStates[currentPly].playedMove = move;

    if (pieceOnFromSquare == Piece::BLACK_KING || pieceOnFromSquare == Piece::WHITE_KING)
    {
      setKingSquare(sideToMove, move.getToSquare());
    }
  }

  void Board::unmakeMove(const Move move)
  {
  }

}