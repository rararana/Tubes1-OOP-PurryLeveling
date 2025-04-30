#ifndef QUEST_HPP
#define QUEST_HPP

#include <iostream>
#include <vector>
#include <string>
#include <utility>

class Quest {
    private:
        int id;
        std::string description;
        char type;
        std::pair<int,int> reward;
        std::string objective;
        int objectiveCount;
        int targetcount;
        bool completed;

    public:
        Quest(int id, std::string description, std::string type,
            std::string objective, int objectiveCount, int targetcount,std::pair<int,int> reward, bool completed);

        int getId() const;
        std::string getDescription() const;
        std::pair<int,int> getReward() const;
        std::string getObjective() const;
        char getType() const;
        std::string getStatus() const;
        bool isCompleted() const;
        void markAsCompleted();
};

class QuestManager {
    private:
        std::vector<Quest> dungeon_quests;
        std::vector<Quest> mob_quests;
        std::vector<Quest> gold_quests;

    public:
        void addQuest(const Quest& quest);
        std::vector<Quest> getAllQuests() const;
        std::vector<Quest> getCompletedDungeonQuests() const;
        std::vector<Quest> getCompletedMobQuests() const;
        std::vector<Quest> getCompletedGoldQuests() const;
        std::vector<Quest> getUncompletedDungeonQuests() const;
        std::vector<Quest> getUncompletedMobQuests() const;
        std::vector<Quest> getUncompletedGoldQuests() const;
        void showAllQuest() const;
        void notifyEvent(const std::string& eventType);
};

#endif QUEST_HPP