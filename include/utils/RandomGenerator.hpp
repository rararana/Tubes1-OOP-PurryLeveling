#ifndef RANDOMGENERATOR_HPP
#define RANDOMGENERATOR_HPP

#include <random>

#pragma once

class RandomGenerator {
private:
    static std::random_device rd;
    static std::mt19937 gen;

public:
    // Inisialisasi generator (optional)
    static void init();

    // Method to generate a random integer dalam range
    static float getFloatRandomValue(float lower = 0, float upper = 1);
    static int getIntRandomValue(int lower = 0, int upper = 1);

    // Method to generate success from a probability value
    static bool roll(float prob);
};

#endif
