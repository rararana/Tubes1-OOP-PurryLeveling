#ifndef DUNGEON_EXCEPTION_HPP
#define DUNGEON_EXCEPTION_HPP

#include <exception>
using namespace std;

class InvalidDungeonRank : public exception {
    const char* what() const noexcept override {
        return "Invalid dungeon rank!";
    }
};

class DungeonAccessDenied : public exception {
    const char* what() const noexcept override {
        return "You do not meet the level requirement to enter this dungeon.";
    }
};

#endif UNGEON_EXCEPTION_HPP
