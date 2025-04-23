#ifndef SAVELOAD_HPP
#define SAVELOAD_HPP

#include <string>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

class SaveLoad {
public:
    SaveLoad(const std::string& folderPath) : folderPath(folderPath) {}

    void loadAllState();
    void saveAllState();

private:
    std::string folderPath;

    void loadState(const std::string& filePath);
    void saveState(const std::string& filePath);
};

#endif
