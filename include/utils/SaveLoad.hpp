#ifndef SAVELOAD_HPP
#define SAVELOAD_HPP

#include <string>
#include <filesystem>
#include <fstream>
#include <iostream>

using namespace std;
namespace fs = filesystem;

class SaveLoad {
    private:
        static string folderPath;

        static void loadFile(const string& filePath);
        static void saveFile(const string& filePath);

    public:
        static void loadGame();
        static void saveGame();
};

#endif
