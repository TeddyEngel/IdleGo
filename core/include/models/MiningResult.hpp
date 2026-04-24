#ifndef MINING_RESULT_HPP
#define MINING_RESULT_HPP

#include "BigNumber.hpp"

struct MiningResult
{
    bool dodged = false;
    bool isCrit = false;
    BigNumber damageDealt = BigNumber(0);
    bool resourceDestroyed = false;
};

#endif
