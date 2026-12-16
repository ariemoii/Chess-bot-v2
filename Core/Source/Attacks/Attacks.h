#ifndef ATTACKS_H_INCLUDED
#define ATTACKS_H_INCLUDED

#include "general.h"
#include "Board/Coord.h"
#include "Board/Color.h"
#include "Helpers/Bitboard.h"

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

    static constexpr u64 BOARD_EDGES = Bitboard::RANK_8 | Bitboard::RANK_1 | Bitboard::FILE_A | Bitboard::FILE_H;
  };

}

#endif