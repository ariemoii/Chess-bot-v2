#ifndef BOARD_H_INCLUDED
#define BOARD_H_INCLUDED

#include "general.h"
#include "Board/Coord.h"
#include "Board/Piece.h"
#include "Helpers/FenUtil.h"
#include "Board/Move.h"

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

    std::array<Piece, 64> getPieceOnSquare() const
    {
      return pieceOnSquare;
    }

    u64 getWhiteKnights() const
    {
      return bitboards[Piece::WHITE_KNIGHT];
    }

    u64 getWhiteBishops() const
    {
      return bitboards[Piece::WHITE_BISHOP];
    }

    u64 getWhiteKings() const
    {
      return bitboards[Piece::WHITE_KING];
    }

    u64 getWhiteRooks() const
    {
      return bitboards[Piece::WHITE_ROOK];
    }

    u64 getWhiteQueens() const
    {
      return bitboards[Piece::WHITE_QUEEN];
    }

    u64 getWhitePawns() const
    {
      return bitboards[Piece::WHITE_PAWN];
    }

    u64 getBlackPawns() const
    {
      return bitboards[Piece::BLACK_PAWN];
    }

    u64 getBlackKnights() const
    {
      return bitboards[Piece::BLACK_KNIGHT];
    }

    u64 getBlackQueens() const
    {
      return bitboards[Piece::BLACK_QUEEN];
    }

    u64 getBlackKings() const
    {
      return bitboards[Piece::BLACK_KING];
    }

    u64 getBlackBischops() const
    {
      return bitboards[Piece::BLACK_BISHOP];
    }

    u64 getBlackRooks() const
    {
      return bitboards[Piece::BLACK_ROOK];
    }

    u64 getWhitePieces() const
    {
      return occupancyWhite;
    }

    u64 getBlackPieces() const
    {
      return occupancyBlack;
    }

    u64 getAllPieces() const
    {
      return allOccupancy;
    }
  };

}

#endif