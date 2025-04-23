#include <iostream>
#include <filesystem>
#include "../include/utils/SaveLoad.hpp"

int main() {
    std::string folderPath;
    
    // Ask user for the folder path
    std::cout << "Masukkan lokasi folder untuk memuat .txt berkas state: ";
    std::cin >> folderPath;

    // Ensure the folder exists before proceeding
    if (!std::filesystem::exists(folderPath) || !std::filesystem::is_directory(folderPath)) {
        std::cerr << "Folder yang dimasukkan tidak valid!" << std::endl;
        return 1;  // Exit if the folder path is not valid
    }

    SaveLoad saveLoad(folderPath);  // Pass folder path to SaveLoad

    // Ask if the player wants to load all saved states
    char choice;
    std::cout << "Apakah Anda ingin memuat semua state? (y/n): ";
    std::cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        saveLoad.loadAllState();  // Load all files in the folder
    }

    // Continue with the game logic...

    // Optionally, save the game state
    std::cout << "Apakah Anda ingin menyimpan state? (y/n): ";
    std::cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        saveLoad.saveAllState();  // Save to all files in the folder
    }

    // Game continues...

    return 0;
}
