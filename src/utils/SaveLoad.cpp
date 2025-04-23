#include "SaveLoad.hpp"

using namespace std;

string SaveLoad::folderPath = "";

void SaveLoad::loadGame() {
    try {
        // input folder path
        cout << "Input folder config: ";
        cin >> folderPath;
        cout << endl;

        // validate folder path
        if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
            cerr << "Folder path is invalid." << endl;
            return;
        }
        
        for (const auto& entry : fs::directory_iterator(folderPath)) {
            // load each file
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                loadFile(entry.path().string());
            }
        }

        cout << "Load success!" << endl;
    } catch (const exception& e) {
        cerr << "Error loading state: " << e.what() << endl;
    }
}

void SaveLoad::saveGame() {
    try {
        // validate folder path
        if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
            std::cerr << "Folder path is invalid." << std::endl;
            return;
        } 
        // save state file
        for (const auto& entry : fs::directory_iterator(folderPath)) {
            // save each file
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                saveFile(entry.path().string());
            }
        }
    } catch (const exception& e) {
        cerr << "Error saving state: " << e.what() << endl;
    }
}

void SaveLoad::loadFile(const string& filePath) {
    ifstream file(filePath);
    if (file.is_open()) {
        string line;
        while (getline(file, line)) {
            cout << "Loaded from " << filePath << ": " << line << endl;
        }
        file.close();
    } else {
        cerr << "Failed to open file: " << filePath << endl;
    }
}

void SaveLoad::saveFile(const std::string& filePath) {
    ofstream file(filePath);
    if (file.is_open()) {
        file << "Game state data\n";
        file.close();
    } else {
        cerr << "Failed to open file: " << filePath << endl;
    }
}
