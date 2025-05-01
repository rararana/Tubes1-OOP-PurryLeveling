#include "SkillPath.hpp"
#include "SkillException.hpp"
#include <iostream>
#include <string>
#include <vector>
using namespace std;

SkillPath::SkillPath(string skillPathName, string baseSkill): skillPathName(skillPathName), baseSkill(baseSkill){}

//Copy constructor
SkillPath::SkillPath(const SkillPath& other): skillPathName(other.skillPathName), baseSkill(other.baseSkill){
    this->advancedSkills = other.advancedSkills;
}

//Destructor
SkillPath::~SkillPath(){
    while(!advancedSkills.empty()){
        advancedSkills.pop();      
    }
}

//Assignment operator
SkillPath& SkillPath::operator=(const SkillPath& other){
    if(this != &other) this->advancedSkills = other.advancedSkills;
    return *this;
}

string SkillPath::getSkillPathName() const{
    return skillPathName;
}

string SkillPath::getBaseSkill() const{
    return baseSkill;
}

void SkillPath::addToSkillPath(Skill *skill){
    advancedSkills.push(skill);
}

Skill& SkillPath::learn(){
    if (advancedSkills.empty()) {
        throw AllSkillPathLearned();
    }
    Skill *newSkill = advancedSkills.front();
    advancedSkills.pop();
    return *newSkill;
}

void SkillPath::removeFromSkillPath() {
    advancedSkills.pop();
}

queue<Skill*> SkillPath::getAdvancedSkills() const{
    return advancedSkills;
}

int SkillPath::numOfSkillLeft() const {
    return advancedSkills.size();
}
queue<Skill*> SkillPath::getAdvancedSkills() const {
    return advancedSkills;
}