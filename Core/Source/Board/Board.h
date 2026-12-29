#ifndef BOARD_H_INCLUDED
#define BOARD_H_INCLUDED

#include "general.h"
#include "Board/Coord.h"
#include "Board/Piece.h"
#include "Board/Move.h"
#include "Board/Color.h"
#include "Board/GameState.h"
#include "Helpers/Position.h"

#include <array>

namespace Chess
{
  class Board
  {
  private:
    u64 bitboards[32] = {0};
    u64 occupancyWhite = 0;
    u64 occupancyBlack = 0;
    u64 allOccupancy = 0;

    std::array<Piece, 64> pieceOnSquare;
    std::array<GameState, 1024> allGameStates;

    // half-move clock
    int currentPly = 0;

    // TODO: update this accordingly
    int plySincePawnPushOrCapture = 0;

    Coord epSquare = Coord::NO_SQUARE;

    Coord whiteKingSquare = Coord::NO_SQUARE;
    Coord blackKingSquare = Coord::NO_SQUARE;

    void handleCastling(const Move move, const Piece pieceMoved);
    void handlePawnMoves(const Move move);

    // returns a read-write reference to the current gamestate
    GameState &currGameState() { return allGameStates[currentPly]; }

  public:
    Board();
    ~Board();

    Color sideToMove = Color::WHITE;

    // returs a read reference to the current gamestate
    const GameState &currGameState() const { return allGameStates[currentPly]; }

    // the main makeMove function. This functio assumes the move it gets is legal, and plays it on the board
    void makeMove(const Move move);

    // the unmakeLastMove function.
    void unmakeLastMove();

    void parsePosition(const PositionInfo &position);

    bool isWhiteToMove() const
    {
      return (sideToMove == Color::WHITE);
    }

    void addPiece(const Piece piece, const Coord square)
    {
      if (piece == Piece::PIECE_NONE)
        return;

      const u64 mask = 1ULL << static_cast<int>(square);

      bitboards[piece] |= mask;
      allOccupancy |= mask;
      pieceOnSquare[square] = piece;

      if (piece >= Piece::BLACK_PAWN && piece <= Piece::BLACK_KING)
        occupancyBlack |= mask;
      else
        occupancyWhite |= mask;
    }

    void removePiece(const Piece piece, const Coord square)
    {
      if (piece == Piece::PIECE_NONE)
        return;
      const u64 mask = 1ULL << square;

      pieceOnSquare[square] = Piece::PIECE_NONE;

      bitboards[piece] &= ~mask;
      allOccupancy &= ~mask;
      occupancyWhite &= ~mask;
      occupancyBlack &= ~mask;
    }

    bool isSquareAttacked(const Coord square, const Color by) const;

    void prettyPrint() const;

    void printBitBoard(const Piece piece) const;

    // getters

    u64 getPieceBitboard(const Piece piece) const
    {
      return bitboards[piece];
    }

    Color getOppositeColor(const Color color) const
    {
      return color == Color::WHITE ? Color::BLACK : Color::WHITE;
    }

    u64 getColorBitboard(const Color color) const
    {
      return (color == Color::BLACK ? occupancyBlack : occupancyWhite);
    }

    u64 getAllPieces() const
    {
      return allOccupancy;
    }

    Piece getPieceOnSquare(const Coord coord) const
    {
      if (coord < 0 || coord >= 64)
        return Piece::PIECE_NONE;
      return pieceOnSquare[coord];
    }

    Coord getEPSquare() const
    {
      return allGameStates[currentPly].getEPSquare();
    }

    Coord getKingSquare(const Color color) const
    {
      return color == Color::WHITE ? whiteKingSquare : blackKingSquare;
    }

    void setKingSquare(const Color color, const Coord newSquare)
    {
      if (color == Color::WHITE)
      {
        whiteKingSquare = newSquare;
      }
      else
      {
        blackKingSquare = newSquare;
      }
    }

    const PositionInfo makePosFromBoard() const;
  };

}

#endif