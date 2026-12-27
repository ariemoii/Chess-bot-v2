#ifndef GAMESTATE_H_INCLUDED
#define GAMESTATE_H_INCLUDED

#include <cstdint>
#include "Board/Piece.h"
#include "Board/Coord.h"
#include "Board/Move.h"

namespace Chess
{
  class GameState
  {
  private:
    // Masks used to preserve all other fields
    static constexpr uint32_t castlingMask = ~(0b1111u);
    static constexpr uint32_t capturedPieceMask = ~(0b11111u << 4);
    static constexpr uint32_t EPSquareMask = ~(0b111111111u << 9);
    static constexpr uint32_t EPSquareBlackMask = ~(0b111111111u << 18);
    static constexpr uint32_t promotionMoveMask = ~(0b1111u << 27);

  public:
    GameState() = default;

    uint32_t gameState = 0;
    Move playedMove = Move(Coord::NO_SQUARE, Coord::NO_SQUARE);

    // Castling rights (bits 0-3)
    static constexpr uint32_t WHITE_KINGSIDE = 0b0001u;
    static constexpr uint32_t WHITE_QUEENSIDE = 0b0010u;
    static constexpr uint32_t BLACK_KINGSIDE = 0b0100u;
    static constexpr uint32_t BLACK_QUEENSIDE = 0b1000u;

    static constexpr uint32_t ALL_CASTLING = 0b1111u;

    // Captured piece (bits 4-8)
    static constexpr uint32_t CAPTURED_PIECE_MASK = 0b11111u << 4;

    // White en passant square (bits 9-17)
    static constexpr uint32_t EP_MASK = 0b111111111u << 9;

    // Black en passant square (bits 18-26)
    static constexpr uint32_t EP_BLACK_MASK = 0b111111111u << 18;

    // Promotion move (bits 27-30)
    static constexpr uint32_t PROMOTION_MASK = 0b1111u << 27;

    uint32_t getCastlingRights(uint32_t mask = ALL_CASTLING) const
    {
      return gameState & mask;
    }

    Piece getCapturedPiece(uint32_t mask = CAPTURED_PIECE_MASK) const
    {
      return static_cast<Piece>((gameState & mask) >> 4);
    }

    Coord getEPSquare(uint32_t mask = EP_MASK) const
    {
      return static_cast<Coord>((gameState & mask) >> 9);
    }

    // Coord getEPSquareBlack(uint32_t mask = EP_BLACK_MASK) const
    // {
    //   return static_cast<Coord>((gameState & mask) >> 18);
    // }

    Coord getPromotionMove(uint32_t mask = PROMOTION_MASK) const
    {
      return static_cast<Coord>((gameState & mask) >> 27);
    }

    void setCastlingRights(uint32_t castleRights)
    {
      gameState &= castlingMask;
      gameState |= (castleRights & ALL_CASTLING);
    }

    void setCapturedPiece(Piece capturedPiece)
    {
      gameState &= capturedPieceMask;
      if (capturedPiece == 0)
        capturedPiece = Piece::PIECE_NONE;
      gameState |= (capturedPiece & 0b11111u) << 4;
    }

    void setEPSquare(Coord EPSquare)
    {
      gameState &= EPSquareMask;
      gameState |= (EPSquare & 0b111111111u) << 9;
    }

    // void setEPSquareBlack(Coord EPSquareBlack)
    // {
    //   gameState &= ~EPSquareBlackMask;
    //   gameState |= (EPSquareBlack & 0b111111111u) << 18;
    // }

    void setPromotionMove(uint32_t promotionTo)
    {
      gameState &= promotionMoveMask;
      gameState |= (promotionTo & 0b1111u) << 27;
    }

    void setMove(Move move)
    {
      playedMove = move;
    }
  };
}

#endif