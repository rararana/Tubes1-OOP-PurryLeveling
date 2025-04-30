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
        int targetCount;
        bool completed;

    public:
        Quest(int id, std::string description, char type,
            std::string objective, int objectiveCount, int targetCount,std::pair<int,int> reward, bool completed);

        int getId() const;
        std::string getDescription() const;
        std::pair<int,int> getReward() const;
        std::string getObjective() const;
        char getType() const;
        std::string getStatus() const;
        int getObjectiveCount() const;
        int getTargetCount() const;
        void setObjectiveCount(int objectiveCount);
        bool isCompleted() const;
        void markAsCompleted();
        void addCount();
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
        std::vector<Quest> getCompletedItemQuests() const;
        std::vector<Quest> getUncompletedDungeonQuests() const;
        std::vector<Quest> getUncompletedMobQuests() const;
        std::vector<Quest> getUncompletedItemQuests() const;
        void showAllQuest() const;
        void notifyEvent(const char eventType, std::string objective);
        void checkComplete();
};

#endif QUEST_HPP