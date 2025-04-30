#include "Quest.hpp"


    // private:
    //     int id;
    //     std::string description;
    //     std::string type;
    //     std::pair<int,int> reward;
    //     std::string objective;
    //     int objectiveCount;
    //     int targetcount;
    //     bool completed;


Quest::Quest(int id, std::string description, char type,
    std::string objective, int objectiveCount, int targetcount, std::pair<int,int> reward, bool completed){
    this->id = id;
    this->description = description;
    this->type = type;
    this->objective = objective;
    this->objectiveCount = 0;
    this->targetcount = targetcount;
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

bool Quest::isCompleted() const{
    return completed;
}
void Quest::markAsCompleted(){
    completed = true;
    std::cout << "Quest " << id << " completed!" << std::endl;
    std::cout << "You got " << reward.first << " exp and " << reward.second << " gold!" << std::endl;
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
    } else if (quest.getType() == 'G') {
        gold_quests.push_back(quest);
    } else {
        std::cout << "Invalid quest type." << std::endl;
    }
}

std::vector<Quest> QuestManager::getAllQuests() const{
    std::vector<Quest> quests;
    quests.insert(quests.end(), dungeon_quests.begin(), dungeon_quests.end());
    quests.insert(quests.end(), mob_quests.begin(), mob_quests.end());
    quests.insert(quests.end(), gold_quests.begin(), gold_quests.end());
    return quests;
}

std::vector<Quest> QuestManager::getCompletedDungeonQuests() const{
    std::vector<Quest> quests;
    for (const auto& quest : dungeon_quests) {
        if (quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}
std::vector<Quest> QuestManager::getCompletedMobQuests() const{
    std::vector<Quest> quests;
    for (const auto& quest : mob_quests) {
        if (quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}
std::vector<Quest> QuestManager::getCompletedGoldQuests() const{
    std::vector<Quest> quests;
    for (const auto& quest : gold_quests) {
        if (quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}
std::vector<Quest> QuestManager::getUncompletedDungeonQuests() const{
    std::vector<Quest> quests;
    for (const auto& quest : dungeon_quests) {
        if (!quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}
std::vector<Quest> QuestManager::getUncompletedMobQuests() const{
    std::vector<Quest> quests;
    for (const auto& quest : mob_quests) {
        if (!quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}
std::vector<Quest> QuestManager::getUncompletedGoldQuests() const{
    std::vector<Quest> quests;
    for (const auto& quest : gold_quests) {
        if (!quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}

void QuestManager::showAllQuest() const{
    std::cout << "QUESTS" << std::endl;
    std::cout << "Dungeon Quests:" << std::endl;
    for (const auto& quest : getUncompletedDungeonQuests()) {
        std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold" << "Status: " << quest.getStatus() << std::endl;
        std::cout << quest.getDescription() << std::endl;
        std::cout << std::endl;
    }
    for (const auto& quest : getCompletedDungeonQuests()) {
        std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold" << "Status: " << quest.getStatus() << std::endl;
        std::cout << quest.getDescription() << std::endl;
        std::cout << std::endl;
    }
    for (const auto& quest : getUncompletedMobQuests()) {
        std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold" << "Status: " << quest.getStatus() << std::endl;
        std::cout << quest.getDescription() << std::endl;
        std::cout << std::endl;
    }
    for (const auto& quest : getCompletedMobQuests()) {
        std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold" << "Status: " << quest.getStatus() << std::endl;
        std::cout << quest.getDescription() << std::endl;
        std::cout << std::endl;
    }
    for (const auto& quest : getUncompletedGoldQuests()) {
        std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold" << "Status: " << quest.getStatus() << std::endl;
        std::cout << quest.getDescription() << std::endl;
        std::cout << std::endl;
    }
    for (const auto& quest : getCompletedGoldQuests()) {
        std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold" << "Status: " << quest.getStatus() << std::endl;
        std::cout << quest.getDescription() << std::endl;
        std::cout << std::endl;
    }
}
void QuestManager::notifyEvent(const std::string& eventType){
    
}


