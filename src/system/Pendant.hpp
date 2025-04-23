#pragma once
#include "Items.hpp"
using namespace std;

class Pendant : public Items {
public:
    Pendant(string id, string name, char rarity, int baseStat);
    void use() const override;
};