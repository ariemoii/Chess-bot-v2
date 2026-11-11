#include "Board/Board.h"
#include "Board/Piece.h"
#include "Board/Move.h"
#include "Board/Coord.h"
#include "Board/Color.h"

#include <memory>
#include <gtest/gtest.h>
#include <array>

using namespace Chess;

struct BOARDTEST : testing::Test
{
  std::unique_ptr<Chess::Board> board = std::make_unique<Board>();

  BOARDTEST()
  {
  }

  ~BOARDTEST()
  {
  }
};

TEST_F(BOARDTEST, BitBoardsStartEmptyTest)
{
  EXPECT_EQ(0, board->getAllPieces());
}

TEST_F(BOARDTEST, AddPieceTest)
{
  board->addPiece(Piece::WHITE_KNIGHT, Coord::a2);
  u64 answerBoard = (1ULL << Chess::Coord::a2);
  EXPECT_EQ(answerBoard, board->getPieceBitboard(Piece::WHITE_KNIGHT));
  EXPECT_EQ(answerBoard, board->getColorBitboard(Color::WHITE));
  EXPECT_EQ(answerBoard, board->getAllPieces());
  EXPECT_EQ(0, board->getPieceBitboard(Piece::WHITE_QUEEN));
  EXPECT_EQ(0, board->getColorBitboard(Color::BLACK));

  EXPECT_EQ(board->getPieceOnSquare(Coord::a2), Piece::WHITE_KNIGHT);
}

TEST_F(BOARDTEST, RemovePieceTest)
{
  board->addPiece(Piece::WHITE_KNIGHT, Coord::a2);
  u64 answerBoard = (1ULL << Coord::a2);

  ASSERT_EQ(answerBoard, board->getPieceBitboard(Piece::WHITE_KNIGHT));
  ASSERT_EQ(answerBoard, board->getColorBitboard(Color::WHITE));
  ASSERT_EQ(answerBoard, board->getAllPieces());
  ASSERT_EQ(0, board->getPieceBitboard(Piece::WHITE_QUEEN));
  ASSERT_EQ(0, board->getColorBitboard(Color::BLACK));

  board->removePiece(Piece::WHITE_KNIGHT, Coord::a2);

  EXPECT_EQ(0, board->getPieceBitboard(Piece::WHITE_KNIGHT));
  EXPECT_EQ(Piece::PIECE_NONE, board->getPieceOnSquare(Coord::a2));
}

TEST_F(BOARDTEST, MakeLegalMoveTest)
{
  board->addPiece(Piece::WHITE_ROOK, Coord::a1);
  Move move = {Coord::a1, Coord::a5};
  board->makeMove(move);
  u64 answerBoard = (1ULL << Coord::a5);
  EXPECT_EQ(answerBoard, board->getPieceBitboard(Piece::WHITE_ROOK));
}