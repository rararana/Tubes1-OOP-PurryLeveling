#ifndef FACTORY_HPP
#define FACTORY_HPP

#include <memory>
#include <string>

#pragma once

class Character;
class Effect;
class Item;

class Factory {
public:
    static std::shared_ptr<Character> createCharacter(std::string& name);

    static Effect* cloneEffect(const Effect* effect);

    static std::shared_ptr<Item> createItem(const std::string& id);
};

#endif
