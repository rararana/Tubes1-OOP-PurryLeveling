#include "Quest.hpp"
#include "Game.hpp"
#include "Character.hpp"

    // private:
    //     int id;
    //     std::string description;
    //     std::string type;
    //     std::pair<int,int> reward;
    //     std::string objective;
    //     int objectiveCount;
    //     int targetCount;
    //     bool completed;

std::vector<Quest> QuestManager::dungeon_quests;
std::vector<Quest> QuestManager::mob_quests;
std::vector<Quest> QuestManager::item_quests;


Quest::Quest(int id, std::string description, char type,
    std::string objective, int objectiveCount, int targetCount, std::pair<int,int> reward, bool completed){
    this->id = id;
    this->description = description;
    this->type = type;
    this->objective = objective;
    this->objectiveCount = objectiveCount;
    this->targetCount = targetCount;
    this->reward = reward;
    this->completed = completed;
    }

int Quest::getId() const{
    return id;
}
std::string Quest::getDescription() const{
    return description;
}
std::pair<int,int> Quest::getReward() const{
    return reward;
}
std::string Quest::getObjective() const{
    return objective;
}
char Quest::getType() const{
    return type;
}
std::string Quest::getStatus() const{
    if (completed) {
        return "Completed";
    } else {
        return "Not Completed";
    }
}
int Quest::getObjectiveCount() const{
    return objectiveCount;
}
int Quest::getTargetCount() const{
    return targetCount;
}

bool Quest::isCompleted() const{
    return completed;
}
void Quest::markAsCompleted(){
    completed = true;
    std::cout << "Quest " << id << " completed!" << std::endl;
    std::cout << "You got " << reward.first << " exp and " << reward.second << " gold!" << std::endl;
}

void Quest::addCount(){
    objectiveCount++;
}


    // private:
    //     std::vector<Quest> dungeon_quests;
    //     std::vector<Quest> mob_quests;
    //     std::vector<Quest> gold_quests;


void QuestManager::addQuest(const Quest& quest){
    if (quest.getType() == 'D') {
        dungeon_quests.push_back(quest);
    } else if (quest.getType() == 'M') {
        mob_quests.push_back(quest);
    } else if (quest.getType() == 'I') {
        item_quests.push_back(quest);
    } else {
        std::cout << "Invalid quest type." << std::endl;
    }
}

std::vector<Quest>& QuestManager::getDungeonQuests(){
    return dungeon_quests;
}

std::vector<Quest>& QuestManager::getMobQuests(){
    return mob_quests;
}

std::vector<Quest>& QuestManager::getItemQuests(){
    return item_quests;
}

void QuestManager::showAllQuest(){
    QuestManager& qm = Game::getQuestManager();
    std::cout << "QUESTS" << std::endl;
    std::cout << "Dungeon Quests:" << std::endl;

    if (qm.dungeon_quests.empty()){
        std::cout << "No dungeon quests" << std::endl;
    }
    for (Quest& quest : qm.dungeon_quests) {
        if(!quest.isCompleted()){
            std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold " << "Progress: " << quest.getObjectiveCount() << " Status: " << quest.getStatus() << std::endl;
            std::cout << quest.getDescription() << std::endl;
            std::cout << std::endl;
        }
    }
    for (Quest& quest : qm.dungeon_quests) {
        if(quest.isCompleted()){
            std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold " << "Progress: " << quest.getObjectiveCount() << " Status: " << quest.getStatus() << std::endl;
            std::cout << quest.getDescription() << std::endl;
            std::cout << std::endl;
        }
    }

    std::cout << "Mob Quests:" << std::endl;
    if (qm.mob_quests.empty()){
        std::cout << "No mob quests" << std::endl;
    }
    for (Quest& quest : qm.mob_quests) {
        if(!quest.isCompleted()){
            std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold " << "Progress: " << quest.getObjectiveCount() << " Status: " << quest.getStatus() << std::endl;
            std::cout << quest.getDescription() << std::endl;
            std::cout << std::endl;
        }
    }
    for (Quest& quest : qm.mob_quests) {
        if(quest.isCompleted()){
            std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold " << "Progress: " << quest.getObjectiveCount() << " Status: " << quest.getStatus() << std::endl;
            std::cout << quest.getDescription() << std::endl;
            std::cout << std::endl;
        }
    }

    std::cout << "Item Quests:" << std::endl;
    if (qm.item_quests.empty()){
        std::cout << "No item quests" << std::endl;
    }
    for (Quest& quest : qm.item_quests) {
        if(!quest.isCompleted()){
            std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold " << "Progress: " << quest.getObjectiveCount() << " Status: " << quest.getStatus() << std::endl;
            std::cout << quest.getDescription() << std::endl;
            std::cout << std::endl;
        }
    }
    for (Quest& quest : qm.item_quests) {
        if(quest.isCompleted()){
            std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold " << "Progress: " << quest.getObjectiveCount() << " Status: " << quest.getStatus() << std::endl;
            std::cout << quest.getDescription() << std::endl;
            std::cout << std::endl;
        }
    }
}
void QuestManager::notifyEvent(char eventType, const std::string& objective){   
    auto update = [&](std::vector<Quest>& list){
        for (Quest& quest : list){
            std::cout << "[debug] quest objective = '" << quest.getObjective()
          << "', signal = '" << objective << "'\n";

            if (!quest.isCompleted() &&
                quest.getObjective() == objective)
            {
                quest.addCount();
            }
        }
    };

    if (eventType == 'D') {
        update(dungeon_quests);                   
    }
    else if (eventType == 'M') {
        update(mob_quests);
    }
    else if (eventType == 'I') {  
        update(item_quests);
    }
    else {
        std::cerr << "notifyEvent: unknown eventType '" << eventType << "'\n";
    }
}


void QuestManager::checkComplete()
{
    auto finishAndReward = [&](std::vector<Quest>& list){
        for (Quest& quest : list){
            if (!quest.isCompleted() && quest.getObjectiveCount() >= quest.getTargetCount()){
                quest.markAsCompleted();                           
                auto reward  = quest.getReward();
                auto player  = Game::getPlayer();
                player->addExp (reward.first);
                player->addGold(reward.second);
                std::cout << "Congrats! You finished quest '" << quest.getDescription() << "'\n"
                          << "You got " << reward.first  << " exp and " << reward.second << " gold!\n";
            }
        }
    };

    finishAndReward(dungeon_quests);   
    finishAndReward(mob_quests);
    finishAndReward(item_quests);
}


Quest* QuestManager::getQuestById(int id)
{
    for (Quest& q : dungeon_quests)        
        if (q.getId() == id) return &q;    

    for (Quest& q : mob_quests)
        if (q.getId() == id) return &q;

    for (Quest& q : item_quests)           
        if (q.getId() == id) return &q;

    return nullptr;                        
}