#include "random.h"

using namespace smath;

std::mt19937 Random::mRandomEngine = std::mt19937();

// Random Number Getter definitions
int Random::getRandomInt()
{
    // Updating the seed
    //updateSeed();

    // Returning some random value
    return mRandomEngine();
}
int Random::getRandomInt(const int& minValue, const int& maxValue)
{
    // Updating the seed
    //updateSeed();

    // Determining which min and max is actually the min and max
    int actualMin = min(minValue, maxValue);
    int actualMax = max(minValue, maxValue);

    // Defining a dsitribution range
    std::uniform_int_distribution range(actualMin, actualMax);

    // Returning a random value within the range
    return range(mRandomEngine);
}
float Random::getRandomFloat(const float& minValue, const float& maxValue)
{
    // Updating the seed
    //updateSeed();

    // Determining which min and max is actually the min and max
    float actualMin = min(minValue, maxValue);
    float actualMax = max(minValue, maxValue);

    // Defining a dsitribution range
    std::uniform_real_distribution<float> range(actualMin, actualMax);

    // Returning a random value within the range
    return range(mRandomEngine);
}

// Random Engine Modifier definitions
void Random::updateSeed()
{
    // Setting seed to be time
    mRandomEngine.seed(std::time(nullptr));
}