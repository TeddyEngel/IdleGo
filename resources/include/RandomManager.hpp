#ifndef RANDOM_MANAGER_HPP
#define RANDOM_MANAGER_HPP

// #include "interfaces/ILifecycle.hpp"
#include "interfaces/IRandomManager.hpp"

class RandomManager : public IRandomManager
{
public:
    bool init() override;
    void deinit() override;
    void update(float deltaTime) override;

    int getRandomValue(int min, int max) const override;
    float getRandomValue(float min, float max) const override;
};

#endif
