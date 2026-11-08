#include "Board/Board.h"
#include "Board/Piece.h"

#include <memory>
#include <gtest/gtest.h>
#include <iostream>

struct BOARDTEST : testing::Test
{
  std::unique_ptr<Chess::Board> board;

  BOARDTEST()
  {
    board = std::make_unique<Chess::Board>();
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
  board->addPiece(Chess::Piece::WHITE_KNIGHT, Chess::Coord::a2);
  u64 answerBoard = (1ULL << Chess::Coord::a2);
  EXPECT_EQ(answerBoard, board->getWhiteKnights());
}

TEST_F(BOARDTEST, RemovePieceTest)
{
  board->addPiece(Chess::Piece::WHITE_KNIGHT, Chess::Coord::a2);
  u64 answerBoard = (1ULL << Chess::Coord::a2);
  ASSERT_EQ(answerBoard, board->getWhiteKnights());

  board->removePiece(Chess::Piece::WHITE_KNIGHT, Chess::Coord::a2);
  EXPECT_EQ(0, board->getWhiteKnights());
}