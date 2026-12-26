#ifndef COORD_H_INCLUDED
#define COORD_H_INCLUDED

namespace Chess
{

  // h8 = 63, a1 = 0
  // clang-format off
  enum Coord {
    a1, b1, c1, d1, e1, f1, g1, h1, //  0 ..  7
    a2, b2, c2, d2, e2, f2, g2, h2, //  8 .. 15
    a3, b3, c3, d3, e3, f3, g3, h3, // 16 .. 23
    a4, b4, c4, d4, e4, f4, g4, h4, // 24 .. 31
    a5, b5, c5, d5, e5, f5, g5, h5, // 32 .. 39
    a6, b6, c6, d6, e6, f6, g6, h6, // 40 .. 47
    a7, b7, c7, d7, e7, f7, g7, h7, // 48 .. 55
    a8, b8, c8, d8, e8, f8, g8, h8, // 56 .. 63
    NO_SQUARE
    };
  // clang-format on
  inline Coord operator+(Coord from, int offset)
  {
    return static_cast<Coord>(static_cast<int>(from) + offset);
  }

  inline Coord operator-(Coord from, int offset)
  {
    return static_cast<Coord>(static_cast<int>(from) + offset);
  }
}

#endif
