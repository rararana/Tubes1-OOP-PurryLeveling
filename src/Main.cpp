#include <iostream>
#include <filesystem>
#include "SaveLoad.hpp"

int main() {

    SaveLoad::loadGame();

    // if (!std::filesystem::exists(folderPath) || !std::filesystem::is_directory(folderPath)) {
    //     std::cerr << "Folder yang dimasukkan tidak valid!" << std::endl;
    //     return 1;  
    // }

    // char choice;
    // std::cout << "Apakah Anda ingin memuat semua state? (y/n): ";
    // std::cin >> choice;

    // if (choice == 'y' || choice == 'Y') {
    //     saveLoad.loadAllState();  
    // }

    // // isi game

    // // don't save it for now soalnya ntar isi .txt keganti semua
    // std::cout << "Apakah Anda ingin menyimpan state? (y/n): ";
    // std::cin >> choice;

    // if (choice == 'y' || choice == 'Y') {
    //     saveLoad.saveAllState();
    // }

    return 0;
}
