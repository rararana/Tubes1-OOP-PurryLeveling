#ifndef RANDOMGENERATOR_HPP
#define RANDOMGENERATOR_HPP

#include <random>

class RandomGenerator {
private:
    std::random_device rd;
    std::mt19937 gen;
    std::uniform_real_distribution<> dist;

public:
    // Constructor
    RandomGenerator(int lower = 0, int upper = 1);

    // Function to generate a random number
    int getRandomValue();

    // Untuk ngecek apakah sukses atau tidak sesuai input probabilitas
    bool roll(float prob);
};

#endif
