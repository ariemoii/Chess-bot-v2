#ifndef ATTACKS_H_INCLUDED
#define ATTACKS_H_INCLUDED

#include "general.h"
#include "Board/Coord.h"
#include "Board/Color.h"

#include <vector>

namespace Chess
{

  class Attacks
  {
  private:
    static void generateKnightMovementTable();
    static u64 generateKnightMovementSquare(const Coord square);

    static u64 generateSlidingPieceMovementSquare(const Coord square, const std::vector<int> directions);

    static void generateRookMovementTable();

    static void generateBishopMovementTable();

    static void generateQueenMovementTable();

    static void generateKingMovementTable();
    static u64 generateKingMovementSquare(const Coord square);

    static void generatePawnAttackTable();
    static u64 generatePawnAttackSquare(const Coord square, const Color color);
    static u64 generateWhitePawnAttackSquare(const Coord square);
    static u64 generateBlackPawnAttackSquare(const Coord square);

    static std::vector<u64> createAllBlockerBitBoards(const u64 movement);

  public:
    Attacks();
    ~Attacks();

    static u64 pawnAttack[2][64];
    static u64 knightMovement[64];
    static u64 rookMovement[64];
    static u64 bishopMovement[64];
    static u64 queenMovement[64];
    static u64 kingMovement[64];

    static void initialize();

    // temp: perhaps move later to private
    static u64 generateBishopAttackSquare(const Coord square);
    static u64 generateRookAttackSquare(const Coord square);
    static u64 generateQueenAttackSquare(const Coord square);

    static constexpr u64 FILE_A = 0x0101010101010101ULL;
    static constexpr u64 FILE_B = 0x0202020202020202ULL;
    static constexpr u64 FILE_C = 0x0404040404040404ULL;
    static constexpr u64 FILE_D = 0x0808080808080808ULL;
    static constexpr u64 FILE_E = 0x1010101010101010ULL;
    static constexpr u64 FILE_F = 0x2020202020202020ULL;
    static constexpr u64 FILE_G = 0x4040404040404040ULL;
    static constexpr u64 FILE_H = 0x8080808080808080ULL;

    static constexpr u64 RANK_1 = 0x00000000000000FFULL;
    static constexpr u64 RANK_2 = 0x000000000000FF00ULL;
    static constexpr u64 RANK_3 = 0x0000000000FF0000ULL;
    static constexpr u64 RANK_4 = 0x00000000FF000000ULL;
    static constexpr u64 RANK_5 = 0x000000FF00000000ULL;
    static constexpr u64 RANK_6 = 0x0000FF0000000000ULL;
    static constexpr u64 RANK_7 = 0x00FF000000000000ULL;
    static constexpr u64 RANK_8 = 0xFF00000000000000ULL;

    static constexpr u64 BOARD_EDGES = RANK_8 | RANK_1 | FILE_A | FILE_H;
  };

}

#endif