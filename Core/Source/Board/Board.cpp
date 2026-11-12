#include "Board/Board.h"
#include "Board/Move.h"
#include "Board/Piece.h"
#include "Helpers/FenUtil.h"

#include <iostream>

namespace Chess
{

  Board::Board()
  {
    pieceOnSquare.fill(Piece::PIECE_NONE);
  }
  Board::~Board() {}

  void Board::parsePosition(const PositionInfo position)
  {
    pieceOnSquare = position.squares;
    for (int sq = 0; sq < pieceOnSquare.size(); sq++)
    {
      addPiece(pieceOnSquare[sq], static_cast<Coord>(sq));
    }
  }

  void Board::printBitBoard(const Piece piece) const
  {
    const u64 bitboard = bitboards[piece];
    for (int rank = 7; rank >= 0; --rank)
    {
      for (int file = 0; file < 8; ++file)
      {
        int square = rank * 8 + file;
        std::cout << ((bitboard & (1ULL << square)) ? "1 " : "0 ");
      }
      std::cout << '\n';
    }

    std::cout << "a b c d e f g h\n";
  }

  void Board::printBitBoard(const u64 bitboard) const
  {
    for (int rank = 7; rank >= 0; --rank)
    {
      for (int file = 0; file < 8; ++file)
      {
        int square = rank * 8 + file;
        std::cout << ((bitboard & (1ULL << square)) ? "1 " : "0 ");
      }
      std::cout << '\n';
    }

    std::cout << "a b c d e f g h\n";
  }

  void Board::makeMove(const Move move)
  {
    const Piece pieceOnFromSquare = pieceOnSquare[move.fromSquare];
    const Piece pieceOnToSquare = pieceOnSquare[move.toSquare];
    addPiece(pieceOnFromSquare, move.toSquare);
    removePiece(pieceOnToSquare, move.toSquare);
    removePiece(pieceOnFromSquare, move.fromSquare);
    pieceOnSquare[move.fromSquare] = Piece::PIECE_NONE;
    pieceOnSquare[move.fromSquare] = pieceOnFromSquare;
  }

  void Board::prettyPrint() const
  {
    constexpr char pieceToChar[Piece::NUM_PIECE + 5] = {
        'N', 'R', 'B', 'K', 'Q', 'P',
        'n', 'r', 'b', 'k', 'q', 'p', '.', '.'};

    for (int i = 7; i >= 0; --i)
    {
      std::cout << i + 1 << " ";

      for (int j = 0; j < 8; ++j)
      {
        const int idx = 8 * i + j;
        const u64 mask = 1ULL << idx;

        bool foundPiece = false;

        for (int k = 0; k < Piece::NUM_PIECE; ++k)
        {
          if (bitboards[k] & mask)
          {
            std::cout << pieceToChar[k] << ' ';
            foundPiece = true;
            break;
          }
        }

        if (!foundPiece)
          std::cout << ". ";
      }

      std::cout << '\n';
    }

    std::cout << "  a b c d e f g h\n";
  }
}