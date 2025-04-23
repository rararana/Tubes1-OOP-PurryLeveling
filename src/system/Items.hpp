#include <string>
#include <memory>
#include <iostream>
#include <vector>
#include "Inventory.hpp"

class Items {
protected:
    std::string id;
    std::string name;
    std::string rarity; // S, A, B, C, D, E
    int baseStat;
    int level;
    int price;

public:
    Items(std::string id, std::string name, std::string rarity, int baseStat, int level = 0);

    virtual ~Items() = default;

    virtual std::string getType() const = 0;
    virtual void use() const = 0;

    // Operator Overloading
    virtual bool operator==(const Items& other) const;

    std::string getID() const;
    std::string getName() const;
    std::string getRarity() const;
    int getBaseStat() const;
    int getLevel() const;
    int getPrice() const;

    // Optional: virtual untuk operator+, jika nanti kamu ingin override
    // virtual Inventory& operator+(Inventory& inv); 
};
