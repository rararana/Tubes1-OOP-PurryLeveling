#ifndef SKILL_EXCEPTION_HPP
#define SKILL_EXCEPTION_HPP

#include "Exception.hpp"
using namespace std;

class EffectCapacityFull : public Exception {
    public:
        const char* what() const noexcept override {
            return "Effects capacity overload!";
        }
};

class NoEffectInSkill : public Exception {
    public:
        const char* what() const noexcept override {
            return "This skill has no effect.";
        }
};

class NoEffectFound : public Exception {
    public:
        const char* what() const noexcept override {
            return "No effect with such name!";
        }
};

class AllSkillPathLearned : public Exception {
    public:
        const char* what() const noexcept override {
            return "You have learned all skills in this Skill Path.";
        }
};

#endif  // !SKILL_EXCEPTION_HPP