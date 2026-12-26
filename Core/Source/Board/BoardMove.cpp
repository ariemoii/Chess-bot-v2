#include "Board/Board.h"
#include "Board/Move.h"
#include "Board/Piece.h"

#include <iostream>
#include <bitset>

namespace Chess
{
  // handle caslting rights, en passant, everything in between.
  void Board::makeMove(const Move move)
  {
    const Piece pieceOnFromSquare = pieceOnSquare[move.getStartSquare()];
    const Piece pieceOnToSquare = pieceOnSquare[move.getToSquare()];
    addPiece(pieceOnFromSquare, move.getToSquare());
    removePiece(pieceOnToSquare, move.getToSquare());
    removePiece(pieceOnFromSquare, move.getStartSquare());
    pieceOnSquare[move.getStartSquare()] = Piece::PIECE_NONE;
    pieceOnSquare[move.getToSquare()] = pieceOnFromSquare;

    allGameStates[currentPly].setCapturedPiece(pieceOnToSquare);
    allGameStates[currentPly].playedMove = move;

    if (pieceOnFromSquare == Piece::BLACK_KING || pieceOnFromSquare == Piece::WHITE_KING)
    {
      setKingSquare(sideToMove, move.getToSquare());
    }

    handleCastling(move, pieceOnFromSquare);

    handlePawnMoves(move);

    sideToMove = isWhiteToMove() ? Color::BLACK : Color::WHITE;

    currentPly++;
  }

  void Board::unmakeMove(const Move move)
  {
    if (!currentPly)
    {
      std::cout << "Tried to unmake move when none have been played\n";
      return;
    }

    currentPly--;

    sideToMove = isWhiteToMove() ? Color::BLACK : Color::WHITE;

    const Move lastMove = allGameStates[currentPly].playedMove;
    const GameState &gameStateThen = allGameStates[currentPly];

    const Piece capturedPiece = gameStateThen.getCapturedPiece();
    const Piece pieceOnFromSquare = pieceOnSquare[lastMove.getToSquare()];

    // unplay last move
    addPiece(pieceOnFromSquare, lastMove.getStartSquare());
    removePiece(pieceOnFromSquare, lastMove.getToSquare());
    addPiece(capturedPiece, lastMove.getToSquare());

    // if promoted, place pawn back instead of promoted piece
    if (lastMove.isPromotionMove())
    {
      removePiece(pieceOnFromSquare, lastMove.getStartSquare());
      addPiece(isWhiteToMove() ? WHITE_PAWN : BLACK_PAWN, lastMove.getStartSquare());
    }

    const Piece rook = isWhiteToMove() ? WHITE_ROOK : BLACK_ROOK;

    switch (lastMove.getFlags())
    {
    case Move::enPassantFlag:
    {
      const Coord squareBehindPawn = static_cast<Coord>(isWhiteToMove() ? gameStateThen.getEPSquare() - 8 : gameStateThen.getEPSquare() + 8);
      const Piece pawn = isWhiteToMove() ? WHITE_PAWN : BLACK_PAWN;
      addPiece(pawn, squareBehindPawn);
      break;
    }
    case Move::kingCastleFlag:
    {
      removePiece(rook, lastMove.getStartSquare() + 1);
      addPiece(rook, lastMove.getStartSquare() + 3);
      break;
    }
    case Move::queenCastleFlag:
    {
      removePiece(rook, lastMove.getStartSquare() - 1);
      addPiece(rook, lastMove.getStartSquare() - 4);
    }
    }

    if (pieceOnFromSquare == WHITE_KING)
    {
      whiteKingSquare = lastMove.getStartSquare();
    }
    else if (pieceOnFromSquare == BLACK_KING)
    {

      blackKingSquare = lastMove.getStartSquare();
    }
  }

  void Board::handleCastling(const Move move, const Piece pieceMoved)
  {
    uint32_t rights = allGameStates[currentPly].getCastlingRights();
    const int kingSideRookSq = (sideToMove == Color::WHITE) ? 7 : 63;
    const int queenSideRookSq = (sideToMove == Color::WHITE) ? 0 : 56;

    // we moved the black king
    if (pieceMoved == Piece::BLACK_KING)
    {
      allGameStates[currentPly].setCastlingRights(rights & ~GameState::BLACK_KINGSIDE & ~GameState::BLACK_QUEENSIDE);
    }

    // we moved the white king
    if (pieceMoved == Piece::WHITE_KING)
    {
      allGameStates[currentPly].setCastlingRights(rights & ~GameState::WHITE_KINGSIDE & ~GameState::WHITE_QUEENSIDE);
    }

    // we moved or taken kingside rook
    if (move.getStartSquare() == kingSideRookSq || move.getToSquare() == kingSideRookSq)
    {
      allGameStates[currentPly].setCastlingRights(rights & ~(sideToMove == Color::WHITE ? GameState::WHITE_KINGSIDE : GameState::BLACK_KINGSIDE));
    }

    // we moved or taken queenside rook
    if (move.getStartSquare() == queenSideRookSq || move.getToSquare() == queenSideRookSq)
    {
      allGameStates[currentPly].setCastlingRights(rights & ~(sideToMove == Color::WHITE ? GameState::WHITE_QUEENSIDE : GameState::WHITE_KINGSIDE));
    }

    // we have castled kingside
    if (move.getFlags() == Move::kingCastleFlag)
    {
      addPiece((isWhiteToMove() ? Piece::WHITE_ROOK : Piece::BLACK_ROOK), static_cast<Coord>(isWhiteToMove() ? Coord::f1 : Coord::f8));
      removePiece((isWhiteToMove() ? Piece::WHITE_ROOK : Piece::BLACK_ROOK), static_cast<Coord>(kingSideRookSq));
    }

    // we have castled queenside
    if (move.getFlags() == Move::queenCastleFlag)
    {
      addPiece(isWhiteToMove() ? Piece::WHITE_ROOK : Piece::BLACK_ROOK, static_cast<Coord>(isWhiteToMove() ? Coord::d1 : Coord::d8));
      removePiece(isWhiteToMove() ? Piece::WHITE_ROOK : Piece::BLACK_ROOK, static_cast<Coord>(queenSideRookSq));
    }
  }

  void Board::handlePawnMoves(const Move move)
  {
    const Coord squareBehindPawn = static_cast<Coord>(isWhiteToMove() ? move.getToSquare() - 8 : move.getToSquare() + 8);

    if (move.getFlags() == Move::isPawnTwoSquareFlag)
    {
      // we've created an en passant oppertunity
      allGameStates[currentPly].setEPSquare(squareBehindPawn);
    }
    else
    {
      allGameStates[currentPly].setEPSquare(Coord::NO_SQUARE);
    }

    if (move.getFlags() == Move::enPassantFlag)
    {
      // we've played en passant
      removePiece((isWhiteToMove() ? Piece::BLACK_PAWN : Piece::WHITE_PAWN), squareBehindPawn);
    }

    // handle promotion
    switch (move.getFlags())
    {
    case Move::promoteBishopFlag:
      addPiece((isWhiteToMove() ? WHITE_BISHOP : BLACK_BISHOP), move.getToSquare());
      removePiece((isWhiteToMove() ? WHITE_PAWN : BLACK_PAWN), move.getToSquare());
      break;
    case Move::promoteKnightFlag:
      addPiece((isWhiteToMove() ? WHITE_KNIGHT : BLACK_KNIGHT), move.getToSquare());
      removePiece((isWhiteToMove() ? WHITE_PAWN : BLACK_PAWN), move.getToSquare());
      break;
    case Move::promoteQueenFlag:
      addPiece((isWhiteToMove() ? WHITE_QUEEN : BLACK_QUEEN), move.getToSquare());
      removePiece((isWhiteToMove() ? WHITE_PAWN : BLACK_PAWN), move.getToSquare());
      break;
    case Move::promoteRookFlag:
      addPiece((isWhiteToMove() ? WHITE_ROOK : BLACK_ROOK), move.getToSquare());
      removePiece((isWhiteToMove() ? WHITE_PAWN : BLACK_PAWN), move.getToSquare());
      break;
    }
  }
}