#ifndef BOARD_H_INCLUDED
#define BOARD_H_INCLUDED

#include "general.h"
#include "Board/Coord.h"
#include "Board/Piece.h"
#include "Helpers/FenUtil.h"
#include "Board/Move.h"
#include "Board/Color.h"

#include <array>

namespace Chess
{
  class Board
  {
  private:
    u64 bitboards[Piece::NUM_PIECE] = {0};
    u64 occupancyWhite = 0;
    u64 occupancyBlack = 0;
    u64 allOccupancy = 0;

    std::array<Piece, 64> pieceOnSquare;

    Coord epSquare = NO_SQUARE;
    bool whiteCanKingsideCastle;
    bool whiteCanQueensideCastle;
    bool blackCanKingsideCastle;
    bool blackCanQueensideCastle;

    Color sideToMove;

  public:
    Board();
    ~Board();

    void makeMove(const Move move);

    void parsePosition(const PositionInfo position);

    void addPiece(const Piece piece, const Coord square)
    {
      const u64 mask = 1ULL << square;
      bitboards[piece] |= mask;
      allOccupancy |= mask;

      pieceOnSquare[square] = piece;

      const bool isBlack = piece >= Piece::BLACK_PAWN && piece < Piece::NUM_PIECE;
      isBlack ? occupancyBlack |= mask : occupancyWhite |= mask;
    }

    void removePiece(const Piece piece, const Coord square)
    {
      const u64 mask = 1ULL << square;

      pieceOnSquare[square] = Piece::PIECE_NONE;

      bitboards[piece] &= ~mask;
      allOccupancy &= ~mask;
      occupancyWhite &= ~mask;
      occupancyBlack &= ~mask;
    }

    void prettyPrint() const;

    void printBitBoard(const Piece piece) const;

    // getters

    u64 getPieceBitboard(Piece piece) const
    {
      return bitboards[piece];
    }

    u64 getColorBitboard(Color color) const
    {
      return (color == Color::BLACK ? occupancyBlack : occupancyWhite);
    }

    u64 getAllPieces() const
    {
      return allOccupancy;
    }

    Piece getPieceOnSquare(Coord coord) const
    {
      return pieceOnSquare[coord];
    }
  };

}

#endif