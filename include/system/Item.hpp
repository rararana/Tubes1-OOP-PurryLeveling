#include <string>
#include <iostream>

using namespace std;

class Item {
    protected:
        string id;
        string name;
        string type;
        char rarity;
        int level;
        int baseStat;
        int price;
    public:
        Item(string id)
        int getPrice();
        virtual int getType() = 0;
}