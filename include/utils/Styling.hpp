#ifndef STYLING_HPP
#define STYLING_HPP
#include <iostream>
#include <thread>
#include <chrono>

class Styling {
    public:
    static void clearFade(int delayMs, int lines);
    static void clearScreen();
    static void delay(int seconds);
    friend std::ostream& operator<<(std::ostream& os, void (*func)());

    static void Home();
    static void ShopHeader();
    static void BackpackHeader();
    static void SkillTreeHeader();
    static void ExitHeader();
    static void GameOverHeader();
    static void PicPerryHome();
    static void PicPerryExit();
    static void DungeonHeader();
    static void ProfileHeader();
    static void MenuHeader();
    static void QuestHeader();
    static void CoinGachaHeader();
    static void BossHeader();
    static void MobHeader();
};
#endif