#include "Board/Board.h"
#include "Board/Piece.h"
#include "Board/Move.h"
#include "Board/Coord.h"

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
  EXPECT_EQ(answerBoard, board->getWhiteKnights());
  EXPECT_EQ(answerBoard, board->getWhitePieces());
  EXPECT_EQ(answerBoard, board->getAllPieces());
  EXPECT_EQ(0, board->getWhiteQueens());
  EXPECT_EQ(0, board->getBlackPieces());

  std::array<Piece, 64> squares;
  squares.fill(Piece::PIECE_NONE);
  squares[Coord::a2] = Piece::WHITE_KNIGHT;
  EXPECT_EQ(board->getPieceOnSquare(), squares);
}

TEST_F(BOARDTEST, RemovePieceTest)
{
  board->addPiece(Piece::WHITE_KNIGHT, Coord::a2);
  u64 answerBoard = (1ULL << Coord::a2);

  ASSERT_EQ(answerBoard, board->getWhiteKnights());
  ASSERT_EQ(answerBoard, board->getWhitePieces());
  ASSERT_EQ(answerBoard, board->getAllPieces());
  ASSERT_EQ(0, board->getWhiteQueens());
  ASSERT_EQ(0, board->getBlackPieces());

  board->removePiece(Piece::WHITE_KNIGHT, Coord::a2);
  std::array<Piece, 64> squares;
  squares.fill(Piece::PIECE_NONE);
  EXPECT_EQ(0, board->getWhiteKnights());
  EXPECT_EQ(squares, board->getPieceOnSquare());
}

TEST_F(BOARDTEST, MakeLegalMoveTest)
{
  board->addPiece(Piece::WHITE_ROOK, Coord::a1);
  Move move = {Coord::a1, Coord::a5};
  board->makeMove(move);
  u64 answerBoard = (1ULL << Coord::a5);
  EXPECT_EQ(answerBoard, board->getWhiteRooks());
}