#include "Attacks/Attacks.h"
#include "Board/Move.h"
#include "MoveGeneration/MoveList.h"
#include "Board/Board.h"
#include "MoveGeneration/MoveGenerator.h"
#include "Helpers/FenUtil.h"

#include <string>
#include <iostream>
#include <chrono>

using namespace Chess;

Board board;
MoveGenerator mg;

int runPerft(int depth, int maxDepth)
{
  MoveList moves;
  mg.generateLegalMoves(board, moves);
  if (depth == 1 && maxDepth != 1)
  {
    return moves.count;
  }
  if (depth <= 0)
  {
    return 1;
  }

  int numPos = 0;
  for (int idx = 0; idx < moves.count; idx++)
  {

    board.makeMove(moves[idx]);
    if (depth == maxDepth)
    {
      // board.prettyPrint();
    }
    int nodes = runPerft(depth - 1, maxDepth);
    numPos += nodes;
    board.unmakeLastMove();

    if (depth == maxDepth)
    {
      std::cout << intToSquare(moves[idx].getStartSquare()) << intToSquare(moves[idx].getToSquare())
                << ": " << nodes << '\n'; // << " flag = " << moves[idx].getFlags() << "\n";
    }
  }

  return numPos;
}

int readDepth(int argc, char *argv[])
{
  for (int i = 1; i < argc; i++)
  {
    std::string arg = argv[i];
    if (arg.rfind("--depth=", 0) == 0)
    {
      std::string value = arg.substr(8);
      try
      {
        return std::stoi(value);
      }
      catch (...)
      {
      }
    }
  }
  return 0;
}

int main(int argc, char *argv[])
{
  Attacks::initialize();
  PositionInfo p = parseFen("rnbqkbnr/1ppppppp/p7/8/3P4/8/PPP1PPPP/RNBQKBNR w KQkq - 0 2");
  board.parsePosition(p);
  auto start = std::chrono::high_resolution_clock::now();
  int depth = readDepth(argc, argv);
  int numPos = runPerft(depth, depth);
  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> duration = end - start;
  std::cout << "numpos = " << numPos << "\n";
  std::cout << "Took: " << duration.count() << " seconds\n";
  return 0;
}