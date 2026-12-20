#include "Board/Board.h"
#include "Board/Move.h"
#include "Board/Piece.h"
#include "Helpers/FenUtil.h"
#include "Attacks/Attacks.h"
#include "general.h"

namespace Chess
{

  Board::Board()
  {
    pieceOnSquare.fill(Piece::PIECE_NONE);
  }
  Board::~Board() {}

  // TODO: castle rights, en passant
  void Board::parsePosition(const PositionInfo &position)
  {
    pieceOnSquare = position.squares;
    for (int sq = 0; sq < pieceOnSquare.size(); sq++)
    {
      addPiece(pieceOnSquare[sq], static_cast<Coord>(sq));
    }

    if (position.enPassantSquare != Coord::NO_SQUARE)
      epSquare = position.enPassantSquare;

    if (position.whiteCastleKingSide)
    {
      whiteCanKingsideCastle = true;
    }
    if (position.whiteCastleQueenSide)
    {
      whiteCanQueensideCastle = true;
    }
    if (position.blackCastleKingSide)
    {
      blackCanKingsideCastle = true;
    }
    if (position.blackCastleQueenSide)
    {
      blackCanQueensideCastle = true;
    }
  }

  bool Board::isSquareAttacked(const Coord square, const Color by) const
  {
    if (Attacks::pawnAttack[by][square] & (by == Color::WHITE ? bitboards[WHITE_PAWN] : bitboards[BLACK_PAWN]))
      return true;

    if (Attacks::knightLegalMoves(square) & (by == Color::WHITE ? bitboards[WHITE_KNIGHT] : bitboards[BLACK_KNIGHT]))
      return true;

    if (Attacks::rookLegalMoves(allOccupancy, square) & (by == Color::WHITE ? bitboards[WHITE_ROOK] : bitboards[BLACK_ROOK]))
      return true;

    if (Attacks::bishopLegalMoves(allOccupancy, square) & (by == Color::WHITE ? bitboards[WHITE_BISHOP] : bitboards[BLACK_BISHOP]))
      return true;

    if (Attacks::queenLegalMoves(allOccupancy, square) & (by == Color::WHITE ? bitboards[WHITE_QUEEN] : bitboards[BLACK_QUEEN]))
      return true;

    if (Attacks::kingMovement[square] & (by == Color::WHITE ? bitboards[WHITE_KING] : bitboards[BLACK_KING]))
      return true;

    return false;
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

  // handle caslting rights, en passant, everything in between.
  void Board::makeMove(const Move &move)
  {
    const Piece pieceOnFromSquare = pieceOnSquare[move.getStartSquare()];
    const Piece pieceOnToSquare = pieceOnSquare[move.getToSquare()];
    addPiece(pieceOnFromSquare, move.getToSquare());
    removePiece(pieceOnToSquare, move.getToSquare());
    removePiece(pieceOnFromSquare, move.getStartSquare());
    pieceOnSquare[move.getStartSquare()] = Piece::PIECE_NONE;
    pieceOnSquare[move.getToSquare()] = pieceOnFromSquare;
  }

  void Board::unmakeMove(const Move &move)
  {
  }

  void Board::prettyPrint() const
  {
    constexpr char pieceToChar[32] = {
        '.',
        'P',
        'N',
        'B',
        'R',
        'Q',
        'K',
        'p',
        'n',
        'b',
        'r',
        'q',
        'k',
    };

    for (int i = 7; i >= 0; --i)
    {
      std::cout << i + 1 << " ";

      for (int j = 0; j < 8; ++j)
      {
        const int idx = 8 * i + j;
        const u64 mask = 1ULL << idx;

        bool foundPiece = false;

        for (int k = 0; k < Piece::BLACK_KING + 1; ++k)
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