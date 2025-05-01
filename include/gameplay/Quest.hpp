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
        bool isCompleted() const;
        void markAsCompleted();
        void addCount();
};

class QuestManager {
    private:
        static std::vector<Quest> dungeon_quests;
        static std::vector<Quest> mob_quests;
        static std::vector<Quest> gold_quests;

    public:
        void addQuest(const Quest& quest);
        static std::vector<Quest> getAllQuests();
        static std::vector<Quest> getCompletedDungeonQuests();
        static std::vector<Quest> getCompletedMobQuests();
        static std::vector<Quest> getCompletedItemQuests();
        static std::vector<Quest> getUncompletedDungeonQuests();
        static std::vector<Quest> getUncompletedMobQuests();
        static std::vector<Quest> getUncompletedItemQuests();
        static Quest getQuestById(int id);
        static void showAllQuest();
        static void notifyEvent(const char eventType, std::string objective);
        static void checkComplete();
};

#endif 