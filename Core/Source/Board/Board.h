#include "general.h"
#include "Coord.h"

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