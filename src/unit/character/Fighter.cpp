#include <iostream>
#include <vector>
#include <string>
#include <random>

#include "../../../include/utils/Rng.hpp" 
#include "../../../include/unit/character/Character.hpp"
#include "../../../include/skill/Skill.hpp"
#include "../../../include/effect/Effect.hpp"
#include "../../../include/unit/character/Fighter.hpp"

Fighter::Fighter(std::string name)
  : Character(
      name,            // name
      2700,            // health
      1,               // level
      2700,            // max_health
      700,              // health_rgn
      300,             // curr_mana
      300,             // max_mana
      15,              // mana_rgn
      260,             // atk_damage
      100,             // strength
      10,              // agility
      30,              // intelligence
      0,               // exp
      0,               // mastery
      0                // gold
    )
{
    blockChance = 0.1; // 10% chance to block incoming attacks
    Effect* strengthHeal = new healByStrength(); // Create the effect
    skills.push_back(Skill( // add the skill to the skills vector
        "Second Wind",
        50,
        0,
        0,
        1.0,
        strengthHeal
    )); 
    std::cout        << "New Fighter: " << name << " has been born!" << std::endl;
}

Fighter::~Fighter() {}

void Fighter::setBlockChance(int chance) {
    blockChance = chance;
}

float Fighter::getBlockChance() {
    return blockChance;
}

void Fighter::takeDamage(int damage) {
    float roll = randomFloat01();                 // [0.0, 1.0)
    if (roll < blockChance) {               // blockChance range = 0.0–1.0
        std::cout << getName() << " blocked the attack\n";
    } else {
        Unit::takeDamage(damage);
    }
}

void Fighter:: levelUp() {
    level += 1;
    maxHealth += 200;
    healthRgn += 40;
    maxMana += 50;
    manaRgn += 5;
    atkDamage += 20;
    strength += 6;
    intelligence += 2;
    agility += 2;
    mastery += 3;
    if (level % 5 == 0) {
        blockChance += 0.03; // Increase block chance by 3% every 5 levels
    }
    increaseExpCapacity(); // increase exp cap for every level up
}

void Fighter::displayInfo() const {
    Character::displayInfo(); // Call the base class displayInfo
    std::cout << "Block Chance: " << blockChance * 100 << "%" << std::endl;
}

