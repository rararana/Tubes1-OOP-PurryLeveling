#include "Cheat.hpp"
#include "Character.hpp"
#include "Game.hpp"
#include "Dungeon.hpp"
#include "Item.hpp"
#include "Quest.hpp"

void Cheat::finishDungeon(Character* player, Dungeon* d, vector<Quest> dungeon_quests){
    vector<Chamber> ch = d->getChambers();
    for(int i=0; i<ch.size(); i++){
        ch[i].setClearedCheat(true);
    }
    string rank = d->getRank();
    for(int i=0; i<dungeon_quests.size(); i++){
        if(dungeon_quests[i].getObjective() == rank && !dungeon_quests[i].isCompleted()){
            dungeon_quests[i].setObjectiveCount(dungeon_quests[i].getObjectiveCount()+1);
        }
        if(dungeon_quests[i].getObjectiveCount() >= dungeon_quests[i].getTargetCount()){
            dungeon_quests[i].markAsCompleted();
            player->addExp(dungeon_quests[i].getReward().first);
            player->setGold(player->getGold()+dungeon_quests[i].getReward().second);
        }
    }
    cout << "The dungeon falls silent. Your conquest is complete." << endl;
}

void Cheat::finishQuest(Character* player, Quest dungeon_quest){
    dungeon_quest.markAsCompleted();
    player->addExp(dungeon_quest.getReward().first);
    player->setGold(player->getGold()+dungeon_quest.getReward().second);
    cout << "From promise to glory, your mission is complete." << endl;
}

void Cheat::hesoyam(Character* player){
    player->setCurrentHealth(100); // MAX_HP
    player->setGold(player->getGold() + 1000);
    std::shared_ptr<Armor> godArmor = std::make_shared<Armor>("999");
    godArmor->setRarity(Rarity::Mythic);
    Inventory& godInventory = player->getInventory();
    godInventory.addItem(godArmor, 1); 
    cout << player->getName() << " successfully activated hesoyam." << endl;
}

void Cheat::addHP(int amount, Character* player){   
    player->setCurrentHealth(min(100, player->getCurrentHealth()+amount));
    cout << player->getName() << " HP succesfully added by " << amount << "." << endl;
}

void Cheat::addGold(int amount, Character* player){   
    player->setGold(player->getGold()+amount);
    cout << player->getName() << " gold succesfully added by " << amount << "." << endl;
}

void Cheat::resetEffects(Character* player){
    vector<Effect*> eff = player->getActiveEffects();
    for(int i=eff.size()-1; i>=0; i--){
        player->removeEffect(*eff[i]);
        eff.erase(eff.begin()+i);
    }
    cout << "Effect reset successfully!" << endl;
}

void Cheat::godMode(Character* player) {
    player->setIsGod(true); //gabisa kena damage dari attack dan skill
    while(player->getLevel() < 1000) player->levelUp();
    unlockSkillPath(player);
    cout << "The divine favor embraces you. You are beyond harm." << endl;
}


void Cheat::levelUp(int amount, Character* player){
    player->setLevel(player->getLevel()+amount);
    cout << "All skills in skill path is successfully unlocked!" << endl;
}

void Cheat::unlockSkillPath(Character* player){
    std::vector<SkillPath> st = player->getSkillTree();
    std::vector<Effect*> eff = player->getActiveEffects();
    for(int i=0; i<st.size(); i++){
        while(!st[i].getAdvancedSkills().empty()){
            player->addSkill(Game::getSkillsConfig()[st[i].learn().getSkillName()]);
            st[i].learn();
        }
        auto it = find(eff.begin(), eff.end(), st[i].learn().getSkillName());
        eff.erase(it);
    }
    cout << "All skills in skill path is successfully unlocked!" << endl;
}