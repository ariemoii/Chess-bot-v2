#ifndef ATTACKS_H_INCLUDED
#define ATTACKS_H_INCLUDED

#include "general.h"
#include "Board/Piece.h"
#include "Board/Coord.h"

namespace Chess
{

  class Attacks
  {
  private:
    void generateKnightAttackTable();
    u64 generateKnightAttacksSquare(const Coord square);

  public:
    Attacks();
    ~Attacks();

    static u64 pawnAttacks[2][64];
    static u64 knightAttacks[64];

    static constexpr u64 FILE_A = 0x0101010101010101ULL;
    static constexpr u64 FILE_B = 0x0202020202020202ULL;
    static constexpr u64 FILE_C = 0x0404040404040404ULL;
    static constexpr u64 FILE_D = 0x0808080808080808ULL;
    static constexpr u64 FILE_E = 0x1010101010101010ULL;
    static constexpr u64 FILE_F = 0x2020202020202020ULL;
    static constexpr u64 FILE_G = 0x4040404040404040ULL;
    static constexpr u64 FILE_H = 0x8080808080808080ULL;
  };

}

#endif