#pragma once
#include <vector>
#include <string>
#include <map>
#include "Items.hpp"

class Inventory {
private:
    vector<vector<pair<Items*, int>>> grid; // 8x4
    map<string, Items*> equipped;

public:
    Inventory();

    void addItem(Items* item);              // throw if full
    void useItem(const string& id);   // throw if not found
    void printInventory() const;

    Inventory& operator+(Items* item);
};