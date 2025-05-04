#ifndef SKILL_PATH_HPP
#define SKILL_PATH_HPP

#include "Skill.hpp"
#include "../unit/Unit.hpp"
#include <vector>
#include <string>

class SkillPathNode;
void displayTree(const SkillPathNode *node, const std::string &prefix = "", bool isLast = true);

class SkillPathNode
{
public:
    SkillPathNode(const Skill &skill);
    ~SkillPathNode();

    Skill getSkill() const;
    void addChild(SkillPathNode *child);
    bool allChildrenLearned() const;
    SkillPathNode *findNode(const std::string &skillName);

    bool learned;
    bool learnable;

    void displaySkillPath() const;

private:
    Skill skill;
    std::vector<SkillPathNode *> children;
    friend void displayTree(const SkillPathNode *node, const std::string &prefix, bool isLast);
    friend class SkillPath;
};

class SkillPath
{
public:
    SkillPath(SkillPathNode *root);
    ~SkillPath();

    SkillPathNode *getRoot() const;
    SkillPathNode *findNode(const std::string &skillName);
    void displaySkillPath() const;
    void learnSkill(Unit &player);
    SkillPathNode *getNode(const std::string &skillName) const{return root;}

private:
    SkillPathNode *root;
};

#endif