#ifndef GAME_HPP
#define GAME_HPP

#include "Character.hpp"
#include "Inventory.hpp"

class Game {
    private:
        Character* player;
        Inventory backpack;
    public:
        void init();
        void home();
        void end();
};

#endif // GAME_HPP