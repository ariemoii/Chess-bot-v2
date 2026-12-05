#include "MoveGeneration/MoveGenerator.h"
#include "MoveGeneration/MoveList.h"
#include "Attacks/Attacks.h"

#include "general.h"

namespace Chess
{
  MoveList MoveGenerator::generateLegalMoves(const Board &board) const
  {
    MoveList moveList;
    generateLegalKnightMoves(board, moveList);
    generateLegalRookMoves(board, moveList);
    generateLegalBishopMoves(board, moveList);
    generateLegalQueenMoves(board, moveList);
    return moveList;
  }

  void MoveGenerator::generateLegalKnightMoves(const Board &board, MoveList &moveList) const
  {
    u64 knights = (board.sideToMove == Color::WHITE) ? board.getPieceBitboard(WHITE_KNIGHT) : board.getPieceBitboard(BLACK_KNIGHT);
    while (knights)
    {
      Coord from = static_cast<Coord>(popLSB(knights));
      u64 knightAttack = Attacks::knightLegalMoves(from) & ~board.getColorBitboard(board.sideToMove);
      while (knightAttack)
      {
        Coord to = static_cast<Coord>(popLSB(knightAttack));
        moveList.add(Move(from, to));
      }
    }
  }

  void MoveGenerator::generateLegalRookMoves(const Board &board, MoveList &moveList) const
  {
    u64 rooks = (board.sideToMove == Color::WHITE) ? board.getPieceBitboard(WHITE_ROOK) : board.getPieceBitboard(BLACK_ROOK);
    u64 allPieces = board.getAllPieces();
    while (rooks)
    {
      Coord from = static_cast<Coord>(popLSB(rooks));
      u64 rookAttack = Attacks::rookLegalMoves(allPieces, from) & ~board.getColorBitboard(board.sideToMove);
      while (rookAttack)
      {
        Coord to = static_cast<Coord>(popLSB(rookAttack));
        moveList.add(Move(from, to));
      }
    }
  }

  void MoveGenerator::generateLegalBishopMoves(const Board &board, MoveList &moveList) const
  {
    u64 bishops = (board.sideToMove == Color::WHITE) ? board.getPieceBitboard(WHITE_BISHOP) : board.getPieceBitboard(BLACK_BISHOP);
    u64 allPieces = board.getAllPieces();
    while (bishops)
    {
      Coord from = static_cast<Coord>(popLSB(bishops));
      u64 bishopAttacks = Attacks::bishopLegalMoves(allPieces, from) & ~board.getColorBitboard(board.sideToMove);
      while (bishopAttacks)
      {
        Coord to = static_cast<Coord>(popLSB(bishopAttacks));
        moveList.add(Move(from, to));
      }
    }
  }

  void MoveGenerator::generateLegalQueenMoves(const Board &board, MoveList &moveList) const
  {
    u64 queens = (board.sideToMove == Color::WHITE) ? board.getPieceBitboard(WHITE_QUEEN) : board.getPieceBitboard(BLACK_QUEEN);
    u64 allPieces = board.getAllPieces();
    while (queens)
    {
      Coord from = static_cast<Coord>(popLSB(queens));
      u64 queenAttacks = Attacks::queenLegalMoves(allPieces, from) & ~board.getColorBitboard(board.sideToMove);
      while (queenAttacks)
      {
        Coord to = static_cast<Coord>(popLSB(queenAttacks));
        moveList.add(Move(from, to));
      }
    }
  }

}