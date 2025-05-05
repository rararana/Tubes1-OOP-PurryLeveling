#include "Cheat.hpp"
#include "Character.hpp"
#include "Game.hpp"
#include "Dungeon.hpp"
#include "Item.hpp"
#include "Quest.hpp"

#include <memory>

void Cheat::finishDungeon(Dungeon* d){
    std::vector<Chamber> ch = d->getChambers();
    for(int i=0; i<(int)ch.size(); i++){
        ch[i].setClearedCheat(true);
    }
    QuestManager& qm = Game::getQuestManager();
    qm.notifyEvent('D', d->getRank());   
    qm.checkComplete(); 
    std::cout << "The dungeon falls silent. Your conquest is complete." << endl;
}

void Cheat::finishQuest(std::shared_ptr<Character> player, Quest* dungeon_quest){
    dungeon_quest->markAsCompleted();
    for (int i=0; i < dungeon_quest->getTargetCount(); i++){
        dungeon_quest->addCount();
    }
    player->addExp(dungeon_quest->getReward().first);
    player->setGold(player->getGold()+dungeon_quest->getReward().second);
    std::cout << "From promise to glory, your mission is complete." << endl;
}

void Cheat::hesoyam(std::shared_ptr<Character> player){
    player->setCurrentHealth(100); // MAX_HP
    player->setGold(player->getGold() + 1000);
    std::shared_ptr<Armor> godArmor = std::make_shared<Armor>("999");
    godArmor->setRarity(Rarity::Mythic);
    Inventory& godInventory = player->getInventory();
    godInventory.addItem(godArmor, 1); 
    std::cout << player->getName() << " successfully activated hesoyam." << endl;
}

void Cheat::addHP(int amount, std::shared_ptr<Character> player){   
    player->setCurrentHealth(min(100, player->getCurrentHealth()+amount));
    std::cout << player->getName() << " HP succesfully added by " << 100 - player->getCurrentHealth() << "." << endl;
}

void Cheat::addGold(int amount, std::shared_ptr<Character> player){   
    player->setGold(player->getGold()+amount);
    std::cout << player->getName() << " gold succesfully added by " << amount << "." << endl;
}

void Cheat::resetEffects(std::shared_ptr<Character> player){
    std::vector<Effect*> eff = player->getActiveEffects();
    for(int i=eff.size()-1; i>=0; i--){
        player->removeEffect(*eff[i]);
        eff.erase(eff.begin()+i);
    }
    std::cout << "Effect reset successfully!" << endl;
}

void Cheat::godMode(std::shared_ptr<Character> player) {
    player->setIsGod(true); //gabisa kena damage dari attack dan skill
    while(player->getLevel() < 1000) player->levelUp();
    unlockSkillPath(player);
    std::cout << "The divine favor embraces you. You are beyond harm." << endl;
}


void Cheat::levelUp(int amount, std::shared_ptr<Character> player){
    while(amount > 0){
        player->levelUp();
        amount--;
    }
    std::cout << "You are now at level "<< player->getLevel() << '.' << endl;
}

void Cheat::unlockSkillPath(std::shared_ptr<Character> player){
    std::vector<SkillPath*> st = player->getSkillTree();
    std::vector<Skill*> sk = player->getSkills();
    for(int i = 0; i < (int)st.size(); i++) {
        //player->learnSkillPath(i, true);

        while(!st[i]->getAdvancedSkills().empty()) {
            player->addSkill(Game::getSkillsConfig()[st[i]->learn()->getSkillName()]);
            //st[i]->learn();
        }
        std::string baseSkillName = st[i]->getBaseSkill(); 
        auto it = std::find_if(sk.begin(), sk.end(), [&](Skill* s) {
            return s->getSkillName() == baseSkillName;
        });
        if (it != sk.end()) {
            sk.erase(it);
        }
    }
    std::cout << "All skills in skill path is successfully unlocked!" << endl;
}

void Cheat::clearChamber(Dungeon* d, int chamberIdx){
    d->getChambers()[chamberIdx].setClearedCheat(true);
    auto& mobs = d->getChambers()[chamberIdx].getMobsChamber();
    for (auto* m : mobs) {
        m->setCurrentHealth(0);          
    }
    mobs.clear();                        
    d->getChambers()[chamberIdx].setCleared();  
    std::cout << "The Chamber falls silent. The mobs are all gone." << endl;
}


// void Cheat::unlockSkillPath(std::shared_ptr<Character> player){
//     std::vector<SkillPath*> st = player->getSkillTree();
//     std::vector<Skill*> sk = player->getSkills();
//     for(int i=0; i<(int)st.size(); i++){
//         while(!st[i]->getAdvancedSkills().empty()){
//             player->addSkill(Game::getSkillsConfig()[st[i]->learn()->getSkillName()]);
//             st[i]->learn();
//         }
//         std::string baseSkillName = st[i]->getBaseSkill(); 
//         auto it = std::find_if(sk.begin(), sk.end(), [&](const Skill& s) {
//             return s.getSkillName() == baseSkillName;
//         });
//                 sk.erase(it);
//     }
//     std::cout << "All skills in skill path is successfully unlocked!" << endl;
// }