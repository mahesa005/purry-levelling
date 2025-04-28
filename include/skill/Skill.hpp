#ifndef _SKILL_HPP
#define _SKILL_HPP

// #include <string>
#include <iostream>
#include <string>
#include "../effect/Effect.hpp"

using namespace std;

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
    void displaySkill();
};

#endif
