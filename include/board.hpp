#include "types.hpp"

namespace chess
{

  class Board
  {
  public:
    Board();

  private:
    BitBoard WHITE_KNIGHTS_BITBOARD = 0;
    BitBoard BLACK_KNIGHTS_BITBOARD = 0;
  };

}