#include "../../include/utils/RandomGenerator.hpp"
#include <random>

// Constructor
RandomGenerator::RandomGenerator(int lower, int upper): gen(rd()), dist(lower, upper) {}

// Function to generate a random number
int RandomGenerator::getRandomValue() {
    return dist(gen);
}

// Untuk ngecek apakah sukses atau tidak sesuai input probabilitas
bool RandomGenerator::roll(float prob){
    if(dist(gen) < prob) return true;
    return false;
}