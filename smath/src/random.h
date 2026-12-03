#ifndef RANDOM
#pragma once

#include <random>
#include <ctime>
#include "vectors.h"
#include "ivectors.h"
#include "clamping.h"

namespace smath
{
    class Random
    {
    public:

        // Random Number Getters
        static int getRandomInt();
        static int getRandomInt(const int& minValue, const int& maxValue);
        static int getRandomInt(const smath::ivec2& range) { return getRandomInt(range.x, range.y); } 
        static float getRandomFloat(const float& minValue, const float& maxValue);
        static float getRandomFloat(const smath::vec2& range) { return getRandomFloat(range.x, range.y); } 

        // Random Engine Modifiers
        static void updateSeed();


    private:
        static std::mt19937 mRandomEngine;
    };
}

#endif // !RANDOM
