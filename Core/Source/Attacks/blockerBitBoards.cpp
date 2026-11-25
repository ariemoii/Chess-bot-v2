#include "Attacks/Attacks.h"
#include "general.h"

#include <vector>

namespace Chess
{
  std::vector<u64> Attacks::createAllBlockerBitBoards(const u64 movementMask)
  {
    std::vector<int> moveSquareIndices;
    // list of all indices in the movementMask set to 1
    for (int i = 0; i < 64; i++)
    {
      if (((movementMask >> i) & 1) == 1)
      {
        moveSquareIndices.push_back(i);
      }
    }

    int numPatterns = 1 << moveSquareIndices.size();

    // make use of RVO: should be fast idk
    std::vector<u64> blockerBitBoards(numPatterns);

    for (int patternIndex = 0; patternIndex < numPatterns; patternIndex++)
    {
      for (int bitIndex = 0; bitIndex < moveSquareIndices.size(); bitIndex++)
      {
        u64 bit = (patternIndex >> bitIndex) & 1;
        blockerBitBoards[patternIndex] |= (bit << moveSquareIndices[bitIndex]);
      }
    }
    return blockerBitBoards;
  }
}