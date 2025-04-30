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

std::shared_ptr<Character> Factory::createCharacter(std::string& name) {
    if (name == "Assassin")     return std::make_shared<Assassin>(name);
    if (name == "Berserker")    return std::make_shared<Berserker>(name);
    if (name == "Fighter")      return std::make_shared<Fighter>(name);
    if (name == "Mage")         return std::make_shared<Mage>(name);
    if (name == "Necromancer")  return std::make_shared<Necromancer>(name);
    return nullptr;
}

std::unique_ptr<Effect> Factory::cloneEffect(const Effect* effect) {
    std::string name = effect->getEffectName();
    // std::string desc = effect->getDescription();
    // int dur = effect->getDuration();
    // bool self = effect->getTarget();
    if (name == "Burn") return std::make_unique<Burn>();
    if (name == "Strike") return std::make_unique<Strike>();
    if (name == "Bleed") return std::make_unique<Bleed>();
    if (name == "Defense") return std::make_unique<Defense>();
    if (name == "Heal") return std::make_unique<Heal>();
    if (name == "ManaRegen") return std::make_unique<ManaRegen>();
    if (name == "Speed") return std::make_unique<Speed>();
    if (name == "Immunity") return std::make_unique<Immunity>();
    if (name == "Resist") return std::make_unique<Resist>();
    if (name == "Reflect") return std::make_unique<Reflect>();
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
