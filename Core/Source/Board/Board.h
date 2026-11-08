#include "general.h"
#include "Coord.h"
#include "Piece.h"

#ifndef BOARD_H_INCLUDED
#define BOARD_H_INCLUDED

namespace Chess
{
  class Board
  {
  private:
    u64 bitboards[Piece::NUM_PIECE] = {0};

  public:
    Board();
    ~Board();

    void addPiece(Piece piece, Coord square)
    {
      bitboards[piece] |= (1ULL << square);
    }

    void removePiece(Piece piece, Coord square)
    {
      bitboards[piece] &= ~(1ULL << square);
    }

    void printBitBoard(Piece piece);

    // getters
    u64 getWhiteKnights() const
    {
      return bitboards[Piece::WHITE_KNIGHT];
    }

    u64 getWhiteBisschops() const
    {
      return bitboards[Piece::WHITE_BISSHOP];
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

    u64 getBlackBisschops() const
    {
      return bitboards[Piece::BLACK_BISSHOP];
    }

    u64 getBlackRooks() const
    {
      return bitboards[Piece::BLACK_ROOK];
    }

    u64 getWhitePieces() const
    {
      return bitboards[Piece::WHITE_KNIGHT] | bitboards[Piece::WHITE_BISSHOP] | bitboards[Piece::WHITE_KING] | bitboards[Piece::WHITE_ROOK] | bitboards[Piece::WHITE_QUEEN];
    }

    u64 getBlackPieces() const
    {
      return bitboards[Piece::BLACK_BISSHOP] | bitboards[Piece::BLACK_KING] | bitboards[Piece::BLACK_KNIGHT] | bitboards[Piece::BLACK_QUEEN] | bitboards[Piece::BLACK_ROOK];
    }

    u64 getAllPieces() const
    {
      return getWhitePieces() | getBlackPieces();
    }
  };

}

#endif