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
std::vector<Quest> QuestManager::gold_quests;


Quest::Quest(int id, std::string description, char type,
    std::string objective, int targetCount, std::pair<int,int> reward){
    this->id = id;
    this->description = description;
    this->type = type;
    this->objective = objective;
    this->objectiveCount = 0;
    this->targetCount = targetCount;
    this->reward = reward;
    this->completed = false;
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
    } else if (quest.getType() == 'G') {
        gold_quests.push_back(quest);
    } else {
        std::cout << "Invalid quest type." << std::endl;
    }
}

std::vector<Quest> QuestManager::getAllQuests() {
    std::vector<Quest> quests;
    quests.insert(quests.end(), dungeon_quests.begin(), dungeon_quests.end());
    quests.insert(quests.end(), mob_quests.begin(), mob_quests.end());
    quests.insert(quests.end(), gold_quests.begin(), gold_quests.end());
    return quests;
}

std::vector<Quest> QuestManager::getCompletedDungeonQuests() {
    std::vector<Quest> quests;
    for (const auto& quest : dungeon_quests) {
        if (quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}
std::vector<Quest> QuestManager::getCompletedMobQuests() {
    std::vector<Quest> quests;
    for (const auto& quest : mob_quests) {
        if (quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}
std::vector<Quest> QuestManager::getCompletedItemQuests() {
    std::vector<Quest> quests;
    for (const auto& quest : gold_quests) {
        if (quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}
std::vector<Quest> QuestManager::getUncompletedDungeonQuests() {
    std::vector<Quest> quests;
    for (const auto& quest : dungeon_quests) {
        if (!quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}
std::vector<Quest> QuestManager::getUncompletedMobQuests() {
    std::vector<Quest> quests;
    for (const auto& quest : mob_quests) {
        if (!quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}
std::vector<Quest> QuestManager::getUncompletedItemQuests() {
    std::vector<Quest> quests;
    for (const auto& quest : gold_quests) {
        if (!quest.isCompleted()) {
            quests.push_back(quest);
        }
    }
    return quests;
}

void QuestManager::showAllQuest(){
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
    for (const auto& quest : getUncompletedItemQuests()) {
        std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold" << "Status: " << quest.getStatus() << std::endl;
        std::cout << quest.getDescription() << std::endl;
        std::cout << std::endl;
    }
    for (const auto& quest : getCompletedItemQuests()) {
        std::cout << "ID: " << quest.getId()  <<  " Reward: " << quest.getReward().first << " exp, " << quest.getReward().second << " gold" << "Status: " << quest.getStatus() << std::endl;
        std::cout << quest.getDescription() << std::endl;
        std::cout << std::endl;
    }
}
void QuestManager::notifyEvent(const char eventType, std::string objective){
    if(eventType == 'D'){
        std::vector<Quest> quests = getUncompletedDungeonQuests();
        for(auto quest : quests){
            if (quest.getObjective() == objective){
                quest.addCount();
            }
        }
    }
    else if (eventType == 'M'){
        std::vector<Quest> quests = getUncompletedMobQuests();
        for(auto quest : quests){
            if (quest.getObjective() == objective){
                quest.addCount();
            }
        }
    }
    else if (eventType == 'I'){
        std::vector<Quest> quests = getUncompletedItemQuests();
        for(auto quest : quests){
            if (quest.getObjective() == objective){
                quest.addCount();
            }
        }
    }
}

void QuestManager::checkComplete(){
    std::vector<Quest> quests = getAllQuests();
    shared_ptr<Character> player = Game::getPlayer();
    for (auto quest : quests){
        if (quest.getObjectiveCount() >= quest.getTargetCount()){
            quest.markAsCompleted();
            std::pair<int,int> reward = quest.getReward();
            player->addExp(reward.first);
            player->addGold(reward.second);
            std::cout << "Congrats! You finished quest '" << quest.getDescription() << "' " << std::endl;
            std::cout << "You got " << reward.first << " exp and " << reward.second << " gold!" << std::endl;
        }
    }
}

Quest QuestManager::getQuestById(int id){
    std::vector<Quest> quests = QuestManager::getAllQuests();
    for (const auto& quest : quests) {
        if (quest.getId() == id) {
            return quest;
        }
    }
    std::cout << "Quest with ID " << id << " not found." << std::endl;
    return Quest(-1, "", ' ', "", 0, std::make_pair(0, 0)); // return dummy
}
