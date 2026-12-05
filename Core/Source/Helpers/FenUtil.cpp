#include "FenUtil.h"
#include "Board/Piece.h"
#include "Board/Coord.h"

#include <string_view>
#include <sstream>
#include <iostream>

void parseBoard(const std::string &word, Chess::PositionInfo &pInfo)
{

  int file = 0;
  int rank = 7;
  for (char symbol : word)
  {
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
      pInfo.squares[square] = Chess::Piece::WHITE_KNIGHT;
      break;
    case 'R':
      pInfo.squares[square] = Chess::Piece::WHITE_ROOK;
      break;
    case 'B':
      pInfo.squares[square] = Chess::Piece::WHITE_BISHOP;
      break;
    case 'K':
      pInfo.squares[square] = Chess::Piece::WHITE_KING;
      break;
    case 'Q':
      pInfo.squares[square] = Chess::Piece::WHITE_QUEEN;
      break;
    case 'P':
      pInfo.squares[square] = Chess::Piece::WHITE_PAWN;
      break;
    case 'n':
      pInfo.squares[square] = Chess::Piece::BLACK_KNIGHT;
      break;
    case 'r':
      pInfo.squares[square] = Chess::Piece::BLACK_ROOK;
      break;
    case 'b':
      pInfo.squares[square] = Chess::Piece::BLACK_BISHOP;
      break;
    case 'k':
      pInfo.squares[square] = Chess::Piece::BLACK_KING;
      break;
    case 'q':
      pInfo.squares[square] = Chess::Piece::BLACK_QUEEN;
      break;
    case 'p':
      pInfo.squares[square] = Chess::Piece::BLACK_PAWN;
      break;
    default:
      std::cerr << "Unknown chess piece entered the FEN string" << std::endl;
      break;
    }
    file++;
  }
}

void parseBoardState(std::istringstream &iss, Chess::PositionInfo &pInfo)
{
  char side;
  iss >> side;
  pInfo.isWhiteToMove = side == 'w';
  std::string castles;
  iss >> castles;
  for (char c : castles)
  {
    switch (c)
    {
    case 'K':
      pInfo.whiteCastleKingSide = true;
      break;
    case 'Q':
      pInfo.whiteCastleQueenSide = true;
      break;
    case 'k':
      pInfo.blackCastleKingSide = true;
      break;
    case 'q':
      pInfo.blackCastleQueenSide = true;
    }
  }

  // moet nog: en passant square zetten, halfmove clock parsen, fullmove clock parsen
  int sqAsInt = 0;
  std::string squareAsString;
  iss >> squareAsString;
  if (squareAsString != "-")
  {
    // file
    sqAsInt += squareAsString[0] - 'a' + '0';
    // rank
    sqAsInt += (squareAsString[1] - '0') * 8;
    pInfo.enPassantSquare = static_cast<Chess::Coord>(sqAsInt);
  }

  iss >> pInfo.halfMovesSincePawnPushOrPieceCapture;
  iss >> pInfo.fullMoveClock;
}

namespace Chess
{

  void PositionInfo::printInfo()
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

    for (int i = 7; i >= 0; i--)
    {
      for (int j = 0; j < 8; j++)
      {
        const int idx = i * 8 + j;
        std::cout << pieceToChar[squares[idx]] << ' ';
      }
      std::cout << '\n';
    }

    std::cout << "EPsquare = " << enPassantSquare << '\n';
    std::cout << "white kingside castle: " << whiteCastleKingSide << ", queenside castle: " << whiteCastleQueenSide << '\n';
    std::cout << "black kingside castle: " << blackCastleKingSide << ", queenside castle: " << blackCastleQueenSide << '\n';
    std::cout << "halfmove clock: " << halfMovesSincePawnPushOrPieceCapture << '\n';
    std::cout << "fullmove clock: " << fullMoveClock << '\n';
  }

  PositionInfo parseFen(const std::string_view fen)
  {
    PositionInfo pInfo;

    std::istringstream iss(std::string{fen}, std::istringstream::in);
    std::string word;
    iss >> word;
    parseBoard(word, pInfo);
    parseBoardState(iss, pInfo);
    return pInfo;
  };
}