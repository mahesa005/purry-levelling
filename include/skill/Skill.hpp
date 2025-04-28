#ifndef _SKILL_HPP
#define _SKILL_HPP

// #include <string>
#include <iostream>
#include <string>

using namespace std;

class Effect; // Forward declaration

class Skill
{

private:
    string name;
    int manaCost;
    int masteryCost;
    int Damage;
    double effectChance;
    Effect *effect;

public:
    Skill(); // Default constructor
    Skill(string name, int manaCost, int masteryCost, int Damage, double effectChance, Effect *effect);
    ~Skill();                                  // Default constructor
    Skill(const Skill &other);                 // Copy constructor
    Skill &operator=(const Skill &other);      // Copy assignment operator
    bool operator==(const Skill &other) const; // Equality operator
    string getName() const;
    int getManaCost() const;
    void setManaCost(int manaCost);
    int getMasteryCost() const;
    void setMasteryCost(int masteryCost);
    int getDamage() const;
    void setDamage(int Damage);
    double getEffectChance() const;
    void setEffectChance(double effectChance);
    Effect *getEffect() const;
    void *setEffect(Effect *effect);
    void displaySkill();
};

#endif