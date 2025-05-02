#include <iostream>
#include <vector>
#include <string>
#include "../../../include/utils/Rng.hpp" 
#include "../../../include/unit/character/Character.hpp"
#include "../../../include/skill/Skill.hpp"
#include "../../../include/effect/Effect.hpp"
#include "../../../include/unit/character/Assassin.hpp"

Assassin::Assassin(std::string name)
  : Character(
      name,            // name
      2300,            // health
      1,               // level
      2300,            // max_health
      70,              // health_rgn
      600,             // curr_mana
      600,             // max_mana
      50,              // mana_rgn
      220,             // atk_damage
      40,              // strength
      90,             // agility
      20,              // intelligence
      0,               // exp
      0,               // mastery
      0                // gold
    )
    {
    criticalChance = 0.15;         // 20% chance to deal critical damage
    criticalMultiplier = 2.0;     // Critical damage multiplier      // add the skill to the skills vector
    
    // quip
    std::cout << "New Assassin: " << name << " has been born!" << std::endl;
    }

Assassin::~Assassin() {}

void Assassin::setCriticalChance(int chance) {
    criticalChance = chance;
}

float Assassin::getCriticalChance() {
    return criticalChance;
}

void Assassin::setCriticalMultiplier(int multiplier) {
    criticalMultiplier = multiplier;
}

int Assassin::getCriticalMultiplier() {
    return criticalMultiplier;
}

void Assassin::takeDamage(int damage) {
    float roll = randomFloat01() * 100; // rng [0.0, 1.0)
    if (roll < agility * 0.1) {
        damage = 0;
        std::cout << getName() << " dodged the attack!" << endl;
    }// miss chance based on agility            
    Unit::takeDamage(damage); // Call the base class takeDamage method
}

void Assassin::attack(Unit& target) {
    int damage = calculateBaseDamage();
    float roll = randomFloat01();                 // rng [0.0, 1.0)
    if (roll < criticalChance) {            // criticalChance range = 0.0–1.0
        target.takeDamage(damage * criticalMultiplier); // Critical hit
        std::cout << getName() << " landed a critical hit!" << std::endl;
        std::cout << "Critical damage: " << damage * criticalMultiplier << std::endl;
    } else {
        std::cout << getName() << " attacks " << target.getName() << " for " 
                  << damage << " damage!" << std::endl;
        target.takeDamage(damage); // Normal hit
    }
}

void Assassin::levelUp() {
    level += 1;
    maxHealth += 150;
    healthRgn += 5;
    maxMana += 100;
    manaRgn += 10;
    atkDamage += 15;
    strength += 3;
    agility += 6; // Agility gets the most increase
    intelligence += 2;
    mastery += 3;
    criticalChance += 0.02; // Increase critical chance by 2% each level
    if (level % 5 == 0) {
        criticalMultiplier += 0.2; // Increase critical damage multiplier every 5 levels
    }
    increaseExpCapacity(); // increase exp cap for every level up
}

void Assassin::displayInfo() const {
    Character::displayInfo(); // Call the base class displayInfo
    std::cout << "Critical Chance: " << criticalChance * 100 << "%" << std::endl;
    std::cout << "Critical Multiplier: " << criticalMultiplier << std::endl;
}