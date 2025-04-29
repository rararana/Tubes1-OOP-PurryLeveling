#include "Item.hpp"
#include "Character.hpp"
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



class Factory {
    public:
        static shared_ptr<Character> createCharacter(string& name) {
            if (name == "Assassin")     return shared_ptr<Assassin>();
            if (name == "Berserker")    return shared_ptr<Berserker>();
            if (name == "Fighter")      return shared_ptr<Fighter>();
            if (name == "Mage")         return shared_ptr<Mage>();
            if (name == "Necromancer")  return shared_ptr<Necromancer>();
            return nullptr;
        }

        static unique_ptr<Effect> cloneEffect(const Effect* effect) {
            string name = effect->getEffectName();
            if (name == "Burn") return make_unique<Burn>();
            if (name == "Strike") return make_unique<Strike>();
            if (name == "Bleed") return make_unique<Bleed>();
            if (name == "Defense") return make_unique<Defense>();
            if (name == "Heal") return make_unique<Heal>();
            if (name == "ManaRegen") return make_unique<ManaRegen>();
            if (name == "Speed") return make_unique<Speed>();
            if (name == "Immunity") return make_unique<Immunity>();
            if (name == "Resist") return make_unique<Resist>();
            if (name == "Reflect") return make_unique<Reflect>();
            return nullptr;
        }

        static shared_ptr<Item> createItem(const string& id) {
            auto& itemMap = Game::getItemsConfig();
            auto item = itemMap.find(id);
            if (item != itemMap.end()) {
                ItemType type = item->second.getType();
                switch (type) {
                    case ItemType::Armor    : return make_shared<Armor>();
                    case ItemType::Pendant  : return make_shared<Pendant>();
                    case ItemType::Potion   : return make_shared<Potion>();
                    case ItemType::Weapon   : return make_shared<Weapon>();
                    default                 : return nullptr;
                }
            }
            return nullptr;
        }

};