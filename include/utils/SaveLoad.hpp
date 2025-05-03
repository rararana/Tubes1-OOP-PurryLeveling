#ifndef SAVELOAD_HPP
#define SAVELOAD_HPP

#include <string>
#include <filesystem>
#include <fstream>
#include <iostream>
#include "Config.hpp"
#include <map>

#pragma once

using namespace std;
namespace fs = filesystem;

/* TO DO */
// 1. save files
// 2. save game

class SaveLoad {
    private:
        static string folderPath;

        static void loadItemsConfig(const string& filePath);
        static void loadShopConfig(const string& filePath);
        static void loadMobLootConfig(const string& filePath);
        static void loadBackpackConfig(const string& filePath);
        static void loadEquipmentConfig(const string& filePath);
        static void loadPlayerConfig(const string& filePath);
        static void loadQuestConfig(const string& filePath);
        static void loadSecretCodeConfig(const string& filePath);

        static void saveQuestConfig(const string& filePath);
        static void saveItemsConfig(const string& filePath);
        static void saveShopConfig(const string& filePath); //TO DO SHOP
        static void saveMobLootConfig(const string& filePath);
        static void saveBackpackConfig(const string& filePath);
        static void saveEquipmentConfig(const string& filePath);
        static void savePlayerConfig(const string& filePath);
        static void saveSecretCodeConfig(const string& filePath);

    public:

        void setSecretCodeStatus(const std::map<int, SecretCodeConfig>& newStatus);            
        static void loadGame(int type); // 1 load state, 2 new game
        // static void loadState();
        static void saveGame();
};

#endif