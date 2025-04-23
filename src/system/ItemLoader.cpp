#include "ItemLoader.hpp"
#include <sstream>
#include <fstream>
#include <iostream>

std::shared_ptr<Items> ItemLoader::parseItemLine(const std::string& line) {
    if (line.empty() || line[0] == '#') return nullptr;

    std::stringstream ss(line);
    std::string id, name, typeStr;
    char rarity;
    int baseStat;
    std::string eff1, eff2, eff3;

    ss >> id >> name >> typeStr >> rarity >> baseStat >> eff1 >> eff2 >> eff3;

    if (typeStr == "Weapon") {
        return std::make_shared<Weapon>(id, name, rarity, baseStat);
    } else if (typeStr == "Potion") {
        return std::make_shared<Potion>(id, name, rarity, baseStat);
    } else if (typeStr == "Pendant") {
        return std::make_shared<Pendant>(id, name, rarity, baseStat);
    } else if (typeStr == "Armor") {
        ArmorType armorType = BODY; // default
        if (name.find("Head") != std::string::npos) armorType = HEAD;
        else if (name.find("Leg") != std::string::npos) armorType = LEG;
        return std::make_shared<Armor>(id, name, rarity, baseStat, armorType);
    }

    return nullptr;
}

std::vector<std::shared_ptr<Items>> ItemLoader::loadItemsFromFile(const std::string& path) {
    std::ifstream file(path);
    std::string line;
    std::vector<std::shared_ptr<Items>> items;

    if (!file.is_open()) {
        std::cerr << "Failed to open item file: " << path << "\n";
        return items;
    }

    while (std::getline(file, line)) {
        auto item = parseItemLine(line);
        if (item) items.push_back(item);
    }

    return items;
}
