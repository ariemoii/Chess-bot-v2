#include "Board/Board.h"
#include "Board/Move.h"
#include "Board/Piece.h"
#include "Helpers/FenUtil.h"
#include "Helpers/Position.h"
#include "Attacks/Attacks.h"
#include "general.h"

namespace Chess
{

  Board::Board()
  {
    pieceOnSquare.fill(Piece::PIECE_NONE);
  }
  Board::~Board() {}

  void Board::parsePosition(const PositionInfo &position)
  {

    sideToMove = position.isWhiteToMove ? Color::WHITE : Color::BLACK;
    currentPly = position.fullMoveClock * 2 - (sideToMove == Color::WHITE ? 1 : 0);
    plySincePawnPushOrCapture = position.halfMovesSincePawnPushOrPieceCapture;
    pieceOnSquare = position.squares;
    for (int sq = 0; sq < pieceOnSquare.size(); sq++)
    {
      if (pieceOnSquare[sq] == Piece::WHITE_KING)
      {
        whiteKingSquare = static_cast<Coord>(sq);
      }
      if (pieceOnSquare[sq] == Piece::BLACK_KING)
      {
        blackKingSquare = static_cast<Coord>(sq);
      }
      addPiece(pieceOnSquare[sq], static_cast<Coord>(sq));
    }

    if (position.enPassantSquare != Coord::NO_SQUARE)
      epSquare = position.enPassantSquare;

    if (position.whiteCastleKingSide)
    {
      currGameState().setCastlingRights(currGameState().getCastlingRights() | GameState::WHITE_KINGSIDE);
    }
    if (position.whiteCastleQueenSide)
    {
      currGameState().setCastlingRights(currGameState().getCastlingRights() | GameState::WHITE_QUEENSIDE);
    }
    if (position.blackCastleKingSide)
    {
      currGameState().setCastlingRights(currGameState().getCastlingRights() | GameState::BLACK_KINGSIDE);
    }
    if (position.blackCastleQueenSide)
    {
      currGameState().setCastlingRights(currGameState().getCastlingRights() | GameState::BLACK_QUEENSIDE);
    }
  }

  bool Board::isSquareAttacked(const Coord square, const Color by) const
  {
    if (Attacks::pawnAttack[getOppositeColor(by)][square] & (by == Color::WHITE ? bitboards[WHITE_PAWN] : bitboards[BLACK_PAWN]))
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

  const PositionInfo Board::makePosFromBoard() const
  {
    PositionInfo p;
    p.squares = pieceOnSquare;
    uint32_t rights = currGameState().getCastlingRights();
    p.blackCastleKingSide = rights & GameState::BLACK_KINGSIDE;
    p.blackCastleQueenSide = rights & GameState::BLACK_QUEENSIDE;
    p.whiteCastleKingSide = rights & GameState::WHITE_KINGSIDE;
    p.whiteCastleQueenSide = rights & GameState::WHITE_QUEENSIDE;
    p.enPassantSquare = currGameState().getEPSquare();
    p.halfMovesSincePawnPushOrPieceCapture = plySincePawnPushOrCapture;
    p.isWhiteToMove = isWhiteToMove();
    return p;
  }
}