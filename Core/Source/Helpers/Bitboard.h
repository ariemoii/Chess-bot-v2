#ifndef BITBOARD_H_INCLUDED
#define BITBOARD_H_INCLUDED

#include "general.h"

namespace Chess
{
  namespace Bitboard
  {
    inline constexpr u64 FILE_A = 0x0101010101010101ULL;
    inline constexpr u64 FILE_B = 0x0202020202020202ULL;
    inline constexpr u64 FILE_C = 0x0404040404040404ULL;
    inline constexpr u64 FILE_D = 0x0808080808080808ULL;
    inline constexpr u64 FILE_E = 0x1010101010101010ULL;
    inline constexpr u64 FILE_F = 0x2020202020202020ULL;
    inline constexpr u64 FILE_G = 0x4040404040404040ULL;
    inline constexpr u64 FILE_H = 0x8080808080808080ULL;

    inline constexpr u64 RANK_1 = 0x00000000000000FFULL;
    inline constexpr u64 RANK_2 = 0x000000000000FF00ULL;
    inline constexpr u64 RANK_3 = 0x0000000000FF0000ULL;
    inline constexpr u64 RANK_4 = 0x00000000FF000000ULL;
    inline constexpr u64 RANK_5 = 0x000000FF00000000ULL;
    inline constexpr u64 RANK_6 = 0x0000FF0000000000ULL;
    inline constexpr u64 RANK_7 = 0x00FF000000000000ULL;
    inline constexpr u64 RANK_8 = 0xFF00000000000000ULL;
  }
}
#endif