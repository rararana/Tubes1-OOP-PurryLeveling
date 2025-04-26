#ifndef SKILLPATH_HPP
#define SKILLPATH_HPP

#include "Skill.hpp"
#include <string>
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class SkillPath {
private:
    const string skillPathName;
    Skill* baseSkill;
    queue<Skill*> advancedSkills;
public:
    //By default, baseSkill sudah ada di advancedSkills
    SkillPath(string skillPathName, Skill *baseSkill);

    //Copy constructor
    SkillPath(const SkillPath&);

    //Destructor
    ~SkillPath();

    //Assignment operator
    SkillPath& operator=(const SkillPath&);

    string getSkillPathName() const;
    Skill& getBaseSkill() const;

    void addSkill(Skill *skill);
    Skill& learn();
};

#endif