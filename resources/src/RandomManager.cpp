#include "RandomManager.hpp"

#include <ctime>

#include "raylib.h"

bool RandomManager::init()
{
    SetRandomSeed(static_cast<unsigned int>(time(nullptr)));
    return true;
}

void RandomManager::deinit()
{
}

void RandomManager::update(float deltaTime)
{
    (void)deltaTime;
}

int RandomManager::getRandomValue(int min, int max) const
{
    return GetRandomValue(min, max);
}

float RandomManager::getRandomValue(float min, float max) const
{
    return min + static_cast<float>(GetRandomValue(0, 10000)) / 10000.0f * (max - min);
}
