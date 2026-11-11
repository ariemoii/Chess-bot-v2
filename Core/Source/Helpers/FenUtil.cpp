#include "FenUtil.h"
#include "Board/Piece.h"

#include <string_view>
#include <iostream>

namespace Chess
{

  void PositionInfo::printInfo()
  {

    constexpr char pieceToChar[Piece::PIECE_NONE + 3] = {
        'N', 'R', 'B', 'K', 'Q', 'P',
        'n', 'r', 'b', 'k', 'q', 'p', '.', '.'};

    for (int i = 7; i >= 0; i--)
    {
      for (int j = 0; j < 8; j++)
      {
        const int idx = i * 8 + j;
        std::cout << pieceToChar[squares[idx]] << ' ';
      }
      std::cout << '\n';
    }
  }

  PositionInfo parseFen(const std::string_view fen)
  {
    PositionInfo pInfo;

    int file = 0;
    int rank = 7;
    for (char symbol : fen)
    {
      if (symbol == ' ')
        break;
      if (symbol == '/')
      {
        file = 0;
        rank--;
        continue;
      }

      if (std::isdigit(symbol))
      {
        file += symbol - '0';
        continue;
      }

      const int square = rank * 8 + file;
      switch (symbol)
      {
      case 'N':
        pInfo.squares[square] = Piece::WHITE_KNIGHT;
        break;
      case 'R':
        pInfo.squares[square] = Piece::WHITE_ROOK;
        break;
      case 'B':
        pInfo.squares[square] = Piece::WHITE_BISHOP;
        break;
      case 'K':
        pInfo.squares[square] = Piece::WHITE_KING;
        break;
      case 'Q':
        pInfo.squares[square] = Piece::WHITE_QUEEN;
        break;
      case 'P':
        pInfo.squares[square] = Piece::WHITE_PAWN;
        break;
      case 'n':
        pInfo.squares[square] = Piece::BLACK_KNIGHT;
        break;
      case 'r':
        pInfo.squares[square] = Piece::BLACK_ROOK;
        break;
      case 'b':
        pInfo.squares[square] = Piece::BLACK_BISHOP;
        break;
      case 'k':
        pInfo.squares[square] = Piece::BLACK_KING;
        break;
      case 'q':
        pInfo.squares[square] = Piece::BLACK_QUEEN;
        break;
      case 'p':
        pInfo.squares[square] = Piece::BLACK_PAWN;
        break;
      default:
        std::cerr << "Unknown chess piece entered the FEN string" << std::endl;
        break;
      }
      file++;
    }
    return pInfo;
  };
}