#include "../../include/utils/SaveLoad.hpp"

void SaveLoad::loadAllState() {
    try {
        if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
            std::cerr << "Folder path is invalid." << std::endl;
            return;
        }

        // Iterate over all files in the folder and load them
        for (const auto& entry : fs::directory_iterator(folderPath)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                loadState(entry.path().string());
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error loading state: " << e.what() << std::endl;
    }
}

void SaveLoad::saveAllState() {
    try {
        if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
            std::cerr << "Folder path is invalid." << std::endl;
            return;
        }

        // Iterate over all files in the folder and save them
        for (const auto& entry : fs::directory_iterator(folderPath)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                saveState(entry.path().string());
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error saving state: " << e.what() << std::endl;
    }
}

void SaveLoad::loadState(const std::string& filePath) {
    std::ifstream file(filePath);
    if (file.is_open()) {
        std::string line;
        while (getline(file, line)) {
            // Process the file content (parse and load data)
            std::cout << "Loaded from " << filePath << ": " << line << std::endl;
        }
        file.close();
    } else {
        std::cerr << "Failed to open file: " << filePath << std::endl;
    }
}

void SaveLoad::saveState(const std::string& filePath) {
    std::ofstream file(filePath);
    if (file.is_open()) {
        // Example: Save some state (replace with actual game state saving logic)
        file << "Game state data\n";
        file.close();
    } else {
        std::cerr << "Failed to open file: " << filePath << std::endl;
    }
}
