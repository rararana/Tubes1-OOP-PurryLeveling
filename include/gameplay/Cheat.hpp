#ifndef CHEAT_HPP
#define CHEAT_HPP

#include <vector>

class Character;
class Game;
class Dungeon;
class Quest;

class Cheat {
public:
    static void finishDungeon(shared_ptr<Character> player, Dungeon* d, std::vector<Quest> dungeon_quests);
    static void finishQuest(shared_ptr<Character> player, Quest dungeon_quest);
    static void hesoyam(shared_ptr<Character> player);
    static void addHP(int amount, shared_ptr<Character> player);
    static void addGold(int amount, shared_ptr<Character> player);
    static void resetEffects(shared_ptr<Character> player);
    static void godMode(shared_ptr<Character> player);
    static void levelUp(int amount, shared_ptr<Character> player);
    static void unlockSkillPath(shared_ptr<Character> player);
};

#endif