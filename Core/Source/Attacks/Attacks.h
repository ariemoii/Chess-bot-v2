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
    static void initKnightAttacks();
    static u64 generateKnightMovementSquare(const Coord square);

    static u64 generateSlidingPieceMovementSquare(const Coord square, const std::vector<int> directions);

    static void initRookAttacks();

    static void initBishopAttacks();

    static void initQueenAttacks();

    static void initKingAttacks();
    static u64 generateKingMovementSquare(const Coord square);

    static void initPawnAttacks();
    static u64 generatePawnAttackSquare(const Coord square, const Color color);
    static u64 generateWhitePawnAttackSquare(const Coord square);
    static u64 generateBlackPawnAttackSquare(const Coord square);

    // calculate the bishops movement mask without the board edges
    static u64 generateBishopAttackSquare(const Coord square);

    // calculate the bishops movement mask for a certain blocker bitboard
    static u64 generateBishopAttackSquareBlocker(const Coord square, const u64 blockerBitboard);

    // calculate the rook movement mask without the board edges
    static u64 generateRookAttackSquare(const Coord square);

    // calculate the rook movement mask for a certain blocker bitboard
    static u64 generateRookAttackSquareBlocker(const Coord square, const u64 blockerBitboard);

    // calculate the queen movement mask without the board edges
    static u64 generateQueenAttackSquare(const Coord square);

    // create all possible blocker bitboards for the number of legal moves if it were an empty board
    static std::vector<u64> createAllBlockerBitBoards(const u64 movement);

    // calculate the sliding piece attack mask for a certain blocker bitboard
    static u64 generateSlidingPieceAttackSquareBlocker(const Coord square, const u64 blockerBitboard, const std::vector<int> directions);

    // movementMask without the edges of the board
    static u64 rookMasks[64];
    static u64 bishopMasks[64];

    // legal moves for a certain blocker case
    static u64 rookAttacks[64][4096];
    static u64 bishopAttacks[64][512];

    // magic numbers
    static const u64 rookMagics[64];
    static const u64 bishopMagics[64];

    // shift numbers for a square
    static int rookShifts[64];
    static int bishopShifts[64];

  public:
    Attacks();
    ~Attacks();

    static u64 rookLegalMoves(const u64 blockerBitboard, const Coord square);
    static u64 bishopLegalMoves(const u64 blockerBitboard, const Coord square);
    static u64 queenLegalMoves(const u64 blockerBitboard, const Coord square);
    static u64 knightLegalMoves(const Coord square);

    /* holds all movement when the board is empty including the board edges */
    static u64 pawnAttack[2][64];
    static u64 knightMovement[64];
    static u64 rookMovement[64];
    static u64 bishopMovement[64];
    static u64 queenMovement[64];
    static u64 kingMovement[64];

    static void initialize();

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