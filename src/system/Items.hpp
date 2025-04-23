#pragma once
#include <string>
#include <memory>
#include "inventory.hpp"
using namespace std;

class Items {
protected:
    string id;
    string name;
    string rarity;
    int level;
    int price;

public:
    Items(string id, string name, string rarity, int level, int price)
        : id(id), name(name), rarity(rarity), level(level), price(price) {}

    virtual string getType() const = 0; // abstract
    virtual void use() const = 0; // abstract
    virtual ~Items() = default;

//     Function Overloading dan Operator Overloading
// Penggunaan + dapat digunakan untuk menambah sebuah Item kepada Inventory. // jadiin virtual
// Penggunaan == untuk membandingkan objek yang sejenis dan setara.
    // Operator Overloading
    Inventory& operator+(const Items& item) {
        // Implementasi penambahan item ke inventory

        // Misalnya, kita bisa menambahkan item ke dalam inventory di sini
        return *this; // Kembalikan referensi ke objek saat ini
    }

    virtual bool operator==(const Items& other) const {
        return id == other.id && level == other.level;
    }

    string getID() const { return id; }
    string getName() const { return name; }
    string getRarity() const { return rarity; }
    int getLevel() const { return level; }
    int getPrice() const { return price; }
};
