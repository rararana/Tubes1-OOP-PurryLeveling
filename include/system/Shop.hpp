#ifndef SHOP_HPP
#define SHOP_HPP

class Shop {
    public:
        static void openShopMenu();
        static void restockShop();
        static void sellItemMenu();
        static void addStock(string itemName, int amount);
};

#endif