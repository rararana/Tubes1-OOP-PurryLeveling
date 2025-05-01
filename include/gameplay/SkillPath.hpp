#ifndef SKILLPATH_HPP
#define SKILLPATH_HPP

#include "Skill.hpp"
#include <string>
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

#pragma once

class SkillPath {
private:
    const string skillPathName;
    const string baseSkill;
    queue<Skill*> advancedSkills;
public:
    //By default, baseSkill sudah ada di advancedSkills
    SkillPath(string skillPathName, string baseSkill);

    //Copy constructor
    SkillPath(const SkillPath&);

    //Destructor
    ~SkillPath();

    //Assignment operator
    SkillPath& operator=(const SkillPath&);

    string getSkillPathName() const;
    string getBaseSkill() const;

    int numOfSkillLeft() const;

    void addSkill(Skill *skill);
    void removeSkill();
    void addToSkillPath(Skill *skill);
    void removeFromSkillPath();
    Skill& learn();
};

#endif