#include "Items.hpp"
#include <string>

class Potion : public Items {
public:
    Potion(std::string id, std::string name, char rarity, int baseStat);
    void use() const override;
};