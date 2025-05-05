#ifndef CONFIG_HPP
#define CONFIG_HPP

#include "Item.hpp"

#pragma once

class ItemsConfig {
    private:
        const string id;
        const string name;
        const ItemType type;
        const Rarity rarity;
        const int baseStat;
        vector<string> effectsName;
    public:
        ItemsConfig(string _id, string _name, ItemType _type, Rarity rarity, int _baseStat);
        void addEffect(string eff);
        string getId() const;
        string getName() const;
        ItemType getType() const;
        Rarity getRarity() const;
        int getBaseStat() const;
        vector<string>& getEffectName();       
};

class ShopConfig {
    private:
        const string itemName;
        const Rarity rarity;
        const int basePrice;
        int stock;
    public:
        ShopConfig();
        ShopConfig(string _itemName, Rarity _rarity, int _basePrice, int _stock);
        string getItemName() const;
        Rarity getRarity() const;
        int getBasePrice() const;
        int getStock() const;
        void addStock(int add);
        void setStock(int _stock);
        void minusStock(int min);
};

class SecretCodeConfig {
    private:
        int code;
        bool claimed;
    
    public:
        SecretCodeConfig(int _code, bool _claimed);
        SecretCodeConfig();
        int getCode() const;
        bool isClaimed() const ;
        void setClaimed(bool status);
};
#endif