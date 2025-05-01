#include <iostream>
#include <thread>
#include <chrono>
using namespace std;

class Styling {
    public:
    static void Home();
    static void ShopHeader();
    static void BackpackHeader();
    static void SkillTreeHeader();
    static void clearFade(int delayMs = 30, int lines = 30);
    static void ExitHeader();
    static void GameOverHeader();
    static void PicPerryHome();
    static void PicPerryExit();
    static void dungeonHeader();
    static void clearScreen();
    static void delay(int seconds);
    static void ProfileHeader();
    static void MenuHeader();
};