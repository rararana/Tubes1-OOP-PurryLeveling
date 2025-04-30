#ifndef SHOP_HPP
#define SHOP_HPP

#include <map>
#include <string>
#include "Config.hpp"
#include "Quest.hpp"

class Shop {
    private:
        static std::map<std::string, ShopConfig> shopItems; // key = itemName
    public:
        static void openShopMenu();
        static void restockShop();
        static void sellItemMenu();
        static void addStock(std::string itemName, int amount);
};

#endif //!SHOP_HPP