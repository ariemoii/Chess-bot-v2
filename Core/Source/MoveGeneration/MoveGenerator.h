#ifndef MOVEGENERATOR_H_INCLUDED
#define MOVEGENERATOR_H_INCLUDED

#include "Board/Board.h"
#include "Attacks/Attacks.h"
#include "MoveGeneration/MoveList.h"
#include "general.h"

namespace Chess
{
  class MoveGenerator
  {

  private:
    inline int popLSB(u64 &bitBoard) const
    {
      if (!bitBoard)
        return 0;
      int square = std::countr_zero(bitBoard);
      bitBoard &= bitBoard - 1;
      return square;
    }

    u64 pinnedPieceMask = 0ULL;

    void generatePinnedPieceMask(const Board &board);
    void generateLegalKnightMoves(const Board &board, MoveList &moveList) const;
    void generateLegalRookMoves(const Board &board, MoveList &moveList) const;
    void generateLegalBishopMoves(const Board &board, MoveList &moveList) const;
    void generateLegalQueenMoves(const Board &board, MoveList &moveList) const;
    void generateLegalPawnMoves(const Board &board, MoveList &moveList) const;
    void generateLegalKingMoves(const Board &board, MoveList &moveList) const;

  public:
    MoveGenerator() { Attacks::initialize(); }
    void generatePseudoLegalMoves(const Board &board, MoveList &list) const;
    void generateLegalMoves(Board &board, MoveList &list) const;
  };
}

#endif