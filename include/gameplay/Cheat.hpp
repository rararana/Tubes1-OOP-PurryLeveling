#ifndef CHEAT_HPP
#define CHEAT_HPP

#include <vector>
#include <memory>

class Character;
class Game;
class Dungeon;
class Quest;

class Cheat {
public:
    static void finishDungeon(std::shared_ptr<Character> player, Dungeon* d, std::vector<Quest> dungeon_quests);
    static void finishQuest(std::shared_ptr<Character> player, Quest dungeon_quest);
    static void hesoyam(std::shared_ptr<Character> player);
    static void addHP(int amount, std::shared_ptr<Character> player);
    static void addGold(int amount, std::shared_ptr<Character> player);
    static void resetEffects(std::shared_ptr<Character> player);
    static void godMode(std::shared_ptr<Character> player);
    static void levelUp(int amount, std::shared_ptr<Character> player);
    static void unlockSkillPath(std::shared_ptr<Character> player);
};

#endif