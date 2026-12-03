#include "MoveGeneration/MoveGenerator.h"
#include "Board/Move.h"
#include "MoveGeneration/MoveList.h"

#include <vector>

namespace Chess
{
  MoveList MoveGenerator::generateLegalMoves(const Board &board) const
  {
    u64 allPieceBoard = board.getAllPieces();
  }

}