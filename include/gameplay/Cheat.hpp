#ifndef CHEAT_HPP
#define CHEAT_HPP

#include <vector>

class Character;
class Game;
class Dungeon;
class Quest;

class Cheat {
public:
    static void finishDungeon(Character* player, Dungeon* d, std::vector<Quest> dungeon_quests);
    static void finishQuest(Character* player, Quest dungeon_quest);
    static void hesoyam(Character* player);
    static void addHP(int amount, Character* player);
    static void addGold(int amount, Character* player);
    static void resetEffects(Character* player);
    static void godMode(Character* player);
    static void levelUp(int amount, Character* player);
    static void unlockSkillPath(Character* player);
};

#endif