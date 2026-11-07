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
    u64 WHITE_KNIGHTS = 0;
    u64 WHITE_QUEENS = 0;
    u64 WHITE_KINGS = 0;
    u64 WHITE_BISSHOPS = 0;
    u64 WHITE_ROOKS = 0;

    u64 BLACK_KNIGHTS = 0;
    u64 BLACK_QUEENS = 0;
    u64 BLACK_KINGS = 0;
    u64 BLACK_BISSHOPS = 0;
    u64 BLACK_ROOKS = 0;

  public:
    Board();
    ~Board();

    void addPiece(Piece piece, Coord square)
    {
      u64 *bitboard = getCorrectBitBoard(piece);

      (*bitboard) |= (1ULL << square);
    }

    void removePiece(Piece piece, Coord square)
    {
      u64 *bitboard = getCorrectBitBoard(piece);

      (*bitboard) &= ~(1ULL << square);
    }

    u64 *getCorrectBitBoard(Piece piece)
    {
      switch (piece)
      {
      case Piece::WHITE_BISSHOP:
        return &WHITE_BISSHOPS;
      case Piece::WHITE_KNIGHT:
        return &WHITE_KNIGHTS;
      case Piece::WHITE_QUEEN:
        return &WHITE_QUEENS;
      case Piece::WHITE_KING:
        return &WHITE_KINGS;
      case Piece::WHITE_ROOK:
        return &WHITE_ROOKS;
      case Piece::BLACK_BISSHOP:
        return &BLACK_BISSHOPS;
      case Piece::BLACK_KING:
        return &BLACK_KINGS;
      case Piece::BLACK_KNIGHT:
        return &BLACK_KNIGHTS;
      case Piece::BLACK_QUEEN:
        return &BLACK_QUEENS;
      case Piece::BLACK_ROOK:
        return &BLACK_ROOKS;
      }
    }

    // getters
    u64 getWhiteKnights() const
    {
      return WHITE_KNIGHTS;
    }

    u64 getWhiteBisschops() const
    {
      return WHITE_BISSHOPS;
    }

    u64 getWhiteKings() const
    {
      return WHITE_KINGS;
    }

    u64 getWhiteRooks() const
    {
      return WHITE_ROOKS;
    }

    u64 getWhiteQueens() const
    {
      return WHITE_QUEENS;
    }

    u64 getBlackKnights() const
    {
      return BLACK_KNIGHTS;
    }

    u64 getBlackQueens() const
    {
      return BLACK_QUEENS;
    }

    u64 getBlackKings() const
    {
      return BLACK_KINGS;
    }

    u64 getBlackBisschops() const
    {
      return BLACK_BISSHOPS;
    }

    u64 getBlackRooks() const
    {
      return BLACK_ROOKS;
    }

    u64 getWhitePieces() const
    {
      return WHITE_KNIGHTS | WHITE_BISSHOPS | WHITE_QUEENS | WHITE_KINGS | WHITE_ROOKS;
    }

    u64 getBlackPieces() const
    {
      return BLACK_KNIGHTS | BLACK_BISSHOPS | BLACK_QUEENS | BLACK_ROOKS | BLACK_KINGS;
    }

    u64 getAllPieces() const
    {
      return getWhitePieces() | getBlackPieces();
    }
  };

}

#endif