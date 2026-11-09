#include "Helpers/FenUtil.h"

int main()
{
  Chess::PositionInfo p;
  p = Chess::parseFen();
  p.printInfo();
}