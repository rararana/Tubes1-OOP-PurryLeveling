#pragma once
#include <string>
#include <vector>
#include <memory>
#include "Weapon.hpp"
#include "Armor.hpp"
#include "Potion.hpp"
#include "Pendant.hpp"

class ItemLoader {
public:
    static std::shared_ptr<Items> parseItemLine(const std::string& line);
    static std::vector<std::shared_ptr<Items>> loadItemsFromFile(const std::string& path);
};
