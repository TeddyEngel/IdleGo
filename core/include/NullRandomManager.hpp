#ifndef NULL_RANDOM_MANAGER_HPP
#define NULL_RANDOM_MANAGER_HPP

#include "interfaces/IRandomManager.hpp"

class NullRandomManager : public IRandomManager
{
public:
    bool init() override { return true; }
    void deinit() override {}
    void update(float) override {}
    int getRandomValue(int min, int max) const override { return min; }
    float getRandomValue(float min, float max) const override { return min; }
};

#endif
