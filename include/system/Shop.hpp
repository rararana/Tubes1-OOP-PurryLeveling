#ifndef SHOP_HPP
#define SHOP_HPP

#include <map>
#include <string>
#include "Config.hpp"

#pragma once

using namespace std;

class Shop {
    private:
        static map<string, ShopConfig> shopItems; // key = itemName
    public:
        static void openShopMenu();
        static void restockShop();
        static void sellItemMenu();
        static void addStock(shared_ptr<Item> item, int amount);
        static int getShopItemsStock(string name);
        static void setupShopItems();
};

#endif //!SHOP_HPP