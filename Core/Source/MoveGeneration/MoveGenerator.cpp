#include "MoveGeneration/MoveGenerator.h"
#include "MoveGeneration/MoveList.h"
#include "Attacks/Attacks.h"
#include "Board/Board.h"
#include "Board/Piece.h"
#include "Board/Coord.h"
#include "Board/Move.h"

#include "general.h"
#include "Helpers/Bitboard.h"

namespace Chess
{
  MoveList MoveGenerator::generatePseudoLegalMoves(const Board &board) const
  {
    MoveList moveList;
    generateLegalKnightMoves(board, moveList);
    generateLegalRookMoves(board, moveList);
    generateLegalBishopMoves(board, moveList);
    generateLegalQueenMoves(board, moveList);
    generateLegalPawnMoves(board, moveList);
    return moveList;
  }

  MoveList MoveGenerator::generateLegalMoves(Board &board) const
  {
    MoveList pseudo = generatePseudoLegalMoves(board);
    // std::cout << "generated pseudolegalmoves, count = " << pseudo.count << std::endl;
    MoveList legal;

    for (size_t idx = 0; idx < pseudo.count; ++idx)
    {
      // std::cout << "trying move " << pseudo[idx] << std::endl;
      board.makeMove(pseudo[idx]);
      // std::cout << "survived makemove" << std::endl;
      if (!board.isSquareAttacked(board.getKingSquare(board.getOppositeColor(board.sideToMove)), board.sideToMove))
      {
        legal.add(pseudo[idx]);
      }

      // std::cout << "unmaking move" << std::endl;

      board.unmakeMove(pseudo[idx]);
    }

    return legal;
  }

  void MoveGenerator::generatePinnedPieceMask(const Board &board)
  {
    u64 asQueenMoves = Attacks::queenLegalMoves(board.getAllPieces(), board.getKingSquare(board.sideToMove));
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

  void MoveGenerator::generateLegalPawnMoves(const Board &board, MoveList &moveList) const
  {
    u64 pawns = (board.sideToMove == Color::WHITE) ? board.getPieceBitboard(WHITE_PAWN) : board.getPieceBitboard(BLACK_PAWN);
    u64 oppositePieces = board.getColorBitboard(board.getOppositeColor(board.sideToMove));
    // get the home rank of a pawn on a 0-7 rank board for double pawn moves
    int homeRank = (board.sideToMove == Color::WHITE) ? 1 : 6;
    int oppRank = (board.sideToMove == Color::WHITE) ? 6 : 1;

    int pushDir = board.sideToMove == Color::WHITE ? 1 : -1;
    int pushOffset = pushDir * 8;

    u64 epAsBitboard = 0ULL;
    setBit(board.getEPSquare(), epAsBitboard);

    while (pawns)
    {
      Coord from = static_cast<Coord>(popLSB(pawns));

      // pawn attacks
      u64 allPawnMoves = Attacks::pawnAttack[board.sideToMove][from] & oppositePieces;

      // add EP move
      if (epAsBitboard & Attacks::pawnAttack[board.sideToMove][from])
      {
        Move epMove = Move(from, board.getEPSquare());
        epMove.setFlags(Move::enPassantFlag);
        moveList.add(epMove);
      }

      // add single & double push movement
      Piece onSquareInFront = board.getPieceOnSquare(from + pushOffset);
      if (onSquareInFront == Piece::PIECE_NONE)
      {
        setBit(from + pushOffset, allPawnMoves);
        Piece onSquareTwoInFront = board.getPieceOnSquare(from + 2 * pushOffset);
        if ((from / 8) == homeRank && onSquareTwoInFront == Piece::PIECE_NONE)
        {
          Move doublePushMove = Move(from, from + 2 * pushOffset);
          doublePushMove.setFlags(Move::isPawnTwoSquareFlag);
          moveList.add(doublePushMove);
        }
      }

      // generate final pawn moves
      while (allPawnMoves)
      {
        Coord to = static_cast<Coord>(popLSB(allPawnMoves));

        if (from / 8 == oppRank)
        {
          moveList.add(Move(from, to, Move::promoteQueenFlag));
          moveList.add(Move(from, to, Move::promoteBishopFlag));
          moveList.add(Move(from, to, Move::promoteKnightFlag));
          moveList.add(Move(from, to, Move::promoteRookFlag));
          continue;
        }

        moveList.add(Move(from, to));
      }
    }
  }

}