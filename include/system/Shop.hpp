#ifndef SHOP_HPP
#define SHOP_HPP

class Shop {
    private:
        static map<string, ShopConfig> shopItems; // key = itemName
    public:
        static void openShopMenu();
        static void restockShop();
        static void sellItemMenu();
        static void addStock(string itemName, int amount);
};

#endif !SHOP_HPP