#include "../../include/skill/SkillPath.hpp"
#include "../../include/unit/Unit.hpp"
#include "../../include/unit/character/Character.hpp"

#include <iostream>
#include <string>
#include <algorithm>
#include <limits>

constexpr const char *RESET = "\033[0m";
constexpr const char *RED = "\033[31m";
constexpr const char *GREEN = "\033[32m";
constexpr const char *YELLOW = "\033[33m";

void displayTree(const SkillPathNode *node,
                 const std::string &prefix,
                 bool isLast)
{
    std::cout << prefix;
    std::cout << (isLast ? "└── " : "├── ");

    if (node->learned)
        std::cout << GREEN;
    else if (node->learnable)
        std::cout << YELLOW;
    else
        std::cout << RED;

    std::cout << node->skill.getName() << RESET << std::endl;

    std::string childPrefix = prefix + (isLast ? "    " : "│   ");

    for (size_t i = 0; i < node->children.size(); ++i)
    {
        bool lastChild = (i + 1 == node->children.size());
        displayTree(node->children[i], childPrefix, lastChild);
    }
}

// SkillPathNode implementation
SkillPathNode::SkillPathNode(const Skill &skill) : learned(false), learnable(false), skill(skill) {}

SkillPathNode::~SkillPathNode()
{
}

Skill SkillPathNode::getSkill() const
{
    return skill;
}

void SkillPathNode::addChild(SkillPathNode *child)
{
    children.push_back(child);
}

bool SkillPathNode::allChildrenLearned() const
{
    if (children.empty())
    {
        return false;
    }
    for (SkillPathNode *child : children)
    {
        if (!child->learned)
        {
            return false;
        }
    }
    return true;
}

SkillPathNode *SkillPathNode::findNode(const std::string &skillName)
{
    if (skill.getName() == skillName)
    {
        return this;
    }
    for (SkillPathNode *child : children)
    {
        SkillPathNode *result = child->findNode(skillName);
        if (result)
            return result;
    }
    return nullptr;
}

void SkillPathNode::displaySkillPath() const
{
    displayTree(this, "", true);
}

// SkillPath implementation
SkillPath::SkillPath(SkillPathNode *root) : root(root)
{
    root->learnable = false;
    root->learned = true;
    for (SkillPathNode *child : root->children)
    {
        child->learnable = true;
        child->learned = false;
    }
}

SkillPath::~SkillPath()
{
    delete root;
}

SkillPathNode *SkillPath::getRoot() const
{
    return root;
}

SkillPathNode *SkillPath::findNode(const std::string &skillName)
{
    return root ? root->findNode(skillName) : nullptr;
}

void SkillPath::displaySkillPath() const
{
    if (!root)
    {
        std::cout << "Skill path is empty." << std::endl;
        return;
    }
    std::cout << "Skill Path:" << std::endl;
    displayTree(root, "", true);
}

void SkillPath::learnSkill(Unit &player)
{
    if (!root)
    {
        std::cout << "Skill path is empty." << std::endl;
        return;
    }
    displaySkillPath();
    std::cout << "Enter the name of the skill to learn: ";
    std::string skillName;

    // Bersihkan newline tersisa dari input sebelumnya
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    getline(std::cin, skillName);

    SkillPathNode *node = findNode(skillName);
    if (node)
    {
        if (node->learnable && !node->learned && dynamic_cast<Character*>(&player)->getCharacterMastery() >= node->getSkill().getMasteryCost())
        {
            node->learned = true;
            cout << "before: " << dynamic_cast<Character*>(&player)->getCharacterMastery() << endl;
            dynamic_cast<Character*>(&player)->setCharacterExp(dynamic_cast<Character*>(&player)->getCharacterMastery() - node->getSkill().getMasteryCost());
            cout<< "mastery cost: " << node->getSkill().getMasteryCost() << endl;   
            cout << "after: " << dynamic_cast<Character*>(&player)->getCharacterMastery() << endl;
            std::cout << "You have learned the skill: " << node->skill.getName() << std::endl;
            for (SkillPathNode *child : node->children)
            {
                child->learnable = true;
            }
            player.addSkill(node->skill);
            // skills.erase(
            //     std::remove_if(
            //         skills.begin(),
            //         skills.end(),
            //         [&](Skill skill)
            //         {
            //             SkillPathNode *node = findNode(skill.getName());
            //             return node && node->allChildrenLearned();
            //         }),
            //     skills.end());
            for (auto skill : player.getSkills())
            {
                SkillPathNode *node = findNode(skill.getName());
                if (node && node->allChildrenLearned())
                {
                    player.removeSkill(skill);
                }
            }
        }
        else if (node->learned)
        {
            std::cout << "You have already learned the skill: " << node->skill.getName() << std::endl;
        }
        else if (dynamic_cast<Character *>(&player)->getCharacterMastery() >= node->getSkill().getMasteryCost()){
            std::cout << "You don't have enough mastery to learn this skill." << std::endl;
        }
        else
        {
            std::cout << "The skill is not learnable yet." << std::endl;
        }
    }
    else
    {
        std::cout << "Skill not found." << std::endl;
    }
}