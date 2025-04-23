
#include <iostream>
#include <vector>
#include "Chamber.hpp"
#include "Character.hpp"
#include "Mob.hpp"

using namespace std;

    // private:
    //     bool bossRoom;
    //     bool cleared;
    //     vector<Mob> mobList;
    //     double scalingFactor;
    //     int penalty;
    //     int mobMinLevel;
    //     int mobMaxLevel;

Chamber::Chamber(bool bossRoom, double scalingFactor, int min, int max){
    this->bossRoom = bossRoom;
    this->cleared = false;
    this->scalingFactor = scalingFactor;
    this->penalty = 0;
    this->mobMinLevel = min;
    this->mobMaxLevel = max;
    this-> chamberReward = 0;
    // if(bossRoom){
    //     BossMob m;
    //     mobList.push_back(m);
    // } else {
    //     for (int i = 0; i < 5; i++){
    //         //random pilih mob
    //         mobList.push_back();
    //     }
    // }
}

int Chamber::startBattle(Character& player){
    while (!mobList.empty() && player.getCurrentHealth() > 0) {
        // PLAYER
        cout << " [HP:" << player.getCurrentHealth()
                  << "/" << player.getMaxHealth()
                  << "  Mana:" << player.getCurrentMana()
                  << "/" << player.getMaxMana() << "] ";

        cout << "Enemies: ";
        for (size_t i = 0; i < mobList.size(); ++i) {
            cout << " [" << i << "] " 
                      <<  mobList[i].getName()
                      << " (HP " <<  mobList[i].getCurrentHealth()
                      << ") ";
        }

        cout << "Choose action: "
                  << "1) Attack "
                  << "2) Heal "
                  << "3) Use Item "
                  << "4) Use Skill "
                  << "5) Flee "
                  << "> ";

        int choice;
        cin >> choice;

        if (choice == 1) {
            cout << "Select target's index: ";
            size_t idx; std::cin >> idx;
            if (idx <  mobList.size()) {
                int dmg = player.getAttackDamage();
                mobList[idx].takeDamage(dmg);
                cout << "You hit " <<  mobList[idx].getName() << " for " << dmg << " dmg. ";
                if (mobList[idx].getCurrentHealth() <= 0) {
                    cout <<  mobList[idx].getName() << " died. ";
                    mobList.erase(mobList.begin()+idx);
                    setReward(); // belum dimasukin
                }
            }
        }
        else if (choice == 2) { //heal
            player.heal(player.getManaRegen()); 
            cout << "You healed yourself. ";
        }
        else if (choice == 3) { // item
            // if (player.getInventory().empty()) {
            //     cout << "No items! ";
            // } else {
            //     string it = player.getInventory().back();
            //     player.useItem(it);
            //     cout << "Used item: " << it << " ";
            // }
        }
        else if (choice == 4) { // skills
            // if (player.getSkills().empty()) {
            //     cout << "No skills! ";
            // } else {
            //     string sk = player.getSkills().front();
            //     cout << "Using skill " << sk << " ";
            // }
        }
        else if (choice == 5) { //fled
            penalty = 100;   
            return 2;
        }

        // MOB
        for (auto& m :  mobList) {
            int md = m.getAttackDamage();
            player.takeDamage(md);
            cout << m.getName()
                      << " hits you for " << md << " dmg. ";
            if (player.getCurrentHealth()<=0) { //lost
                penalty += 200;
                return 1;
            }
        }
    }
    return 0;
}
void Chamber::setReward(int e, int g){
    chamberReward.exp = e;
    chamberReward.gold = g;
}
Reward Chamber::getReward() const{}
int Chamber::getPenalty() const {
    return penalty;
}

