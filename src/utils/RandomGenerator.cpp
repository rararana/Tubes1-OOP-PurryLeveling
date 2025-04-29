#include "RandomGenerator.hpp"

std::random_device RandomGenerator::rd;
std::mt19937 RandomGenerator::gen(RandomGenerator::rd());


void RandomGenerator::init() {
    gen.seed(rd());
}

int RandomGenerator::getIntRandomValue(int lower, int upper) {
    std::uniform_int_distribution<> dist(lower, upper);
    return dist(gen);
}

float RandomGenerator::getFloatRandomValue(float lower, float upper) {
    std::uniform_int_distribution<> dist(lower, upper);
    return dist(gen);
}

bool RandomGenerator::roll(float prob) {
    std::uniform_real_distribution<> dist(0.0, 1.0);
    return dist(gen) < prob;
}