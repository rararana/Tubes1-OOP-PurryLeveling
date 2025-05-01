#include <memory>
#include "Factory.hpp"
#include "Character.hpp"
#include "Game.hpp"
#include "Item.hpp"
#include "Skill.hpp"
#include "Effect.hpp"

//INCLUDE EFFECT
#include "Wither.hpp"
#include "Leech.hpp"
#include "Empower.hpp"
#include "Devastate.hpp"
#include "Amplify.hpp"
#include "Speed.hpp"
#include "Burn.hpp"
#include "Daze.hpp"
#include "Weak.hpp"
#include "Poison.hpp"
#include "Wound.hpp"
#include "Bleed.hpp"
#include "Rage.hpp"
#include "Infuse.hpp"
#include "Brittle.hpp"
#include "Enchant.hpp"
#include "Drain.hpp"
#include "Strike.hpp"
#include "Defense.hpp"
#include "Heal.hpp"
#include "ManaRegen.hpp"
#include "Resist.hpp"
#include "Immunity.hpp"
#include "Reflect.hpp"

// INCLUDE CHARACTER TYPES
#include "Assassin.hpp"
#include "Berserker.hpp"
#include "Fighter.hpp"
#include "Mage.hpp"
#include "Necromancer.hpp"

#include "SaveLoad.hpp"

std::shared_ptr<Character> Factory::createCharacter(std::string& name) {
    if (name == "Assassin")     return std::make_shared<Assassin>(name);
    if (name == "Berserker")    return std::make_shared<Berserker>(name);
    if (name == "Fighter")      return std::make_shared<Fighter>(name);
    if (name == "Mage")         return std::make_shared<Mage>(name);
    if (name == "Necromancer")  return std::make_shared<Necromancer>(name);
    return nullptr;
}

Effect* Factory::cloneEffect(const Effect* effect) {
    std::string name = effect->getEffectName();
    if (name == "Amplify") return new Amplify();
    if (name == "Bleed") return new Bleed();
    if (name == "Brittle") return new Brittle();
    if (name == "Burn") return new Burn();
    if (name == "Daze") return new Daze();
    if (name == "Defense") return new Defense();
    if (name == "Devastate") return new Devastate();
    if (name == "Drain") return new Drain();
    if (name == "Empower") return new Empower();
    if (name == "Enchant") return new Enchant();
    if (name == "Heal") return new Heal();
    if (name == "Immunity") return new Immunity();
    if (name == "Infuse") return new Infuse();
    if (name == "Leech") return new Leech();
    if (name == "ManaRegen") return new ManaRegen();
    if (name == "Poison") return new Poison();
    if (name == "Rage") return new Rage();
    if (name == "Reflect") return new Reflect();
    if (name == "Resist") return new Resist();
    if (name == "Speed") return new Speed();
    if (name == "Strike") return new Strike();
    if (name == "Weak") return new Weak();
    if (name == "Wither") return new Wither();
    if (name == "Wound") return new Wound();
    return nullptr;
}

std::shared_ptr<Item> Factory::createItem(const std::string& id) {
    auto& itemMap = Game::getItemsConfig();
    auto item = itemMap.find(id);
    if (item != itemMap.end()) {
        ItemType type = item->second.getType();
        switch (type) {
            case ItemType::Armor    : return std::make_shared<Armor>(id);
            case ItemType::Pendant  : return std::make_shared<Pendant>(id);
            case ItemType::Potion   : return std::make_shared<Potion>(id);
            case ItemType::Weapon   : return std::make_shared<Weapon>(id);
            default                 : return nullptr;
        }
    }
    return nullptr;
}
