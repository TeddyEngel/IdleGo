#ifndef I_RANDOM_MANAGER_HPP
#define I_RANDOM_MANAGER_HPP

#include "interfaces/ILifecycle.hpp"

class IRandomManager : public ILifecycle
{
public:
    virtual ~IRandomManager() = default;

    virtual int getRandomValue(int min, int max) const = 0;
    virtual float getRandomValue(float min, float max) const = 0;
};

#endif
