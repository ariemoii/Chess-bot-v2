#ifndef MOVE_H_INCLUDED
#define MOVE_H_INCLUDED

#include "Board/Coord.h"

#include <ostream>

namespace Chess
{

  // refactor this to be inside a single 16-bit integer later

  struct Move
  {

  private:
    unsigned short movevalue = 0;

  public:
    // Flag values
    static constexpr unsigned int noFlag = 0;
    static constexpr unsigned int kingCastleFlag = 0b0001;
    static constexpr unsigned int queenCastleFlag = 0b0011;
    static constexpr unsigned int enPassantFlag = 0b0100;
    static constexpr unsigned int isPawnTwoSquareFlag = 0b0101;

    static constexpr unsigned int promoteQueenFlag = 0b0111;
    static constexpr unsigned int promoteBishopFlag = 0b1000;
    static constexpr unsigned int promoteRookFlag = 0b1001;
    static constexpr unsigned int promoteKnightFlag = 0b1011;

    // mask values
    static constexpr unsigned int startSquareMask = 0b0000000000111111;
    static constexpr unsigned int toSquareMask = 0b0000111111000000;
    static constexpr unsigned int flagMask = 0b1111000000000000;

    Move() = default;
    Move(Coord from, Coord to)
    {
      setStartSquare(from);
      setToSquare(to);
    }

    Move(Coord from, Coord to, unsigned int flags)
    {
      setStartSquare(from);
      setToSquare(to);
      setFlags(flags);
    }

    void setFlags(unsigned int flags)
    {
      movevalue &= ~flagMask;
      movevalue |= (flags << 12);
    }

    void setStartSquare(Coord startSquare)
    {
      movevalue &= ~startSquareMask;
      movevalue |= startSquare;
    }

    void setToSquare(Coord toSquare)
    {
      movevalue &= ~toSquareMask;
      movevalue |= (toSquare << 6);
    }

    Coord getStartSquare() const
    {
      return static_cast<Coord>(movevalue & startSquareMask);
    }

    Coord getToSquare() const
    {
      return static_cast<Coord>((movevalue & toSquareMask) >> 6);
    }

    // rather slow function, prefer looping over bishop, queen, knight, rook, etc
    bool isPromotionMove() const
    {
      return (getFlags() == Move::promoteBishopFlag || getFlags() == Move::promoteRookFlag || getFlags() == Move::promoteQueenFlag || getFlags() == Move::promoteKnightFlag);
    }

    unsigned int getFlags() const
    {
      return (movevalue & flagMask) >> 12;
    }

    friend std::ostream &operator<<(std::ostream &out, Move &m)
    {
      return out << m.getStartSquare() << ' ' << m.getToSquare();
    }
  };

}

#endif