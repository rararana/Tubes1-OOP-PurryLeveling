#ifndef UNIT_EXCEPTION_HPP
#define UNIT_EXCEPTION_HPP

#include <exception>
using namespace std;

class EffectNotFound : public exception {
    public:
        const char* what() const noexcept override {
            return "Effects not found as active effects.";
        }
};

class SkillNotFound : public exception {
    public:
        const char* what() const noexcept override {
            return "Skill not found as character skill.";
        }
};

class AttackInvalidInput : public exception {
    public:
        const char* what() const noexcept override {
            return "Please input the correct number!";
        }
};

class NotEnoughGold : public exception {
    public:
        const char* what() const noexcept override {
            return "You don't have enough gold!";
        }
};

class ManaCostNotEnough : public exception {
    public:
        const char* what() const noexcept override {
            return "Your mana is not enough!";
        }
};

#endif  // !UNIT_EXCEPTION_HPP