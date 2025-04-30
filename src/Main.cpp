#include <iostream>
#include <memory>
#include <thread>
#include <chrono>
#include <random>
#include <cstdlib>
#include <ctime>

int main() {
    srand(time(NULL)); // seed RNG

    int coin = 100;
    int gachaCost = 50;

    if (coin < gachaCost) {
        std::cout << "Not enough coins!" << std::endl;
        return 0;
    }

    coin -= gachaCost;

    const int numBoxes = 5;
    int finalPos = rand() % numBoxes;
    int totalFrames = 15 + finalPos; 
    int pos = 0;

    for (int frame = 0; frame <= totalFrames; ++frame) {
        pos = frame % numBoxes;

        system("clear"); 
        std::cout << "[   ] [   ] [   ] [   ] [   ]\n";
        for (int i = 0; i < numBoxes; ++i) {
            if (i == pos)
                std::cout << "  ↑   ";
            else
                std::cout << "      ";
        }
        std::cout << "\n";

        std::this_thread::sleep_for(std::chrono::milliseconds(100 + frame * 10)); // melambat
    }

    // hasil akhir
    system("clear");
    std::cout << "[   ] [   ] [   ] [   ] [   ]\n";
    for (int i = 0; i < numBoxes; ++i) {
        if (i == finalPos)
            std::cout << "  ↑   ";
        else
            std::cout << "      ";
    }
    std::cout << "\n";

    float winGacha = static_cast<float>(rand()) / RAND_MAX;
    if (winGacha < 0.8) {
        std::cout << "You get 5 coins\n";
        coin += 5;
    } else {
        std::cout << "Congratulations!! You win 300 coins\n";
        coin += 300;
    }

    std::cout << "Current coins: " << coin << std::endl;
    return 0;
}
