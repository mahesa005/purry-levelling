#include <iostream>
#include <vector>
#include <string>
#include <random>

/*
Have to implement:
attack -> menambahkan multiplier
useSkill -> menambahkan multiplier
levelUp -> menambahkan semua stat, namun strength paling besar
reset -> reset multiplier, setelah pertarungan selesai
*/

#include "../../../include/utils/Rng.hpp" 
#include "../../../include/unit/character/Character.hpp"
#include "../../../include/skill/Skill.hpp"
#include "../../../include/effect/Effect.hpp"
#include "../../../include/unit/character/Berserker.hpp"

Berserker::Berserker(std::string name)
    : Character(
        name,            // name
        2550,            // health
        1,               // level
        2550,            // max_health
        750,              // health_rgn
        250,             // curr_mana
        250,             // max_mana
        12,              // mana_rgn
        240,             // atk_damage
        90,              // strength
        40,              // agility
        10,              // intelligence
        0,               // exp
        0,               // mastery
        0                // gold
        )
    {
        rageMultiplier = currentRageMultiplier = 1.1;
        Effect* berserkerRageEffect = new increaseMultiplier(); // Create the effect
        skills.push_back(
            Skill(
                "Berserker Rage",
                50,
                0,
                0,
                1.0,
                berserkerRageEffect  // ← fixed
            )
        );
        // quip
        std::cout << "New Berserker: " << name << " has been born!" << std::endl;
    }

Berserker::~Berserker() {}

void Berserker::setRageMultiplier(float multiplier)
{
    rageMultiplier = multiplier;
}

float Berserker::getRageMultiplier()
{
    return rageMultiplier;
}

void Berserker::setCurrentRageMultiplier(float multiplier) {
    currentRageMultiplier = multiplier;
}

float Berserker::getCurrentRageMultiplier() const {
    return currentRageMultiplier;
}

void Berserker::attack(Unit& target) {
    int damage = calculateBaseDamage();
    target.takeDamage(damage);
    currentRageMultiplier += 0.1; // Increase rage multiplier after each attack
    std::cout << getName() << " attacks " 
              << target.getName() << " for " 
              << damage * currentRageMultiplier << " damage\n";
    std::cout << "Increased Rage Multiplier: " << rageMultiplier << std::endl;
}

void Berserker::levelUp()
{
    level += 1;
    maxHealth += 180;
    healthRgn += 50;
    maxMana += 50;
    manaRgn += 5;
    atkDamage += 18;
    strength += 6; // Strength gets the most increase
    agility += 3;
    intelligence += 1;
    mastery += 3;
    rageMultiplier += 0.05; // Increase rage multiplier by 5% each level
    if (level % 5 == 0)
    {
        rageMultiplier += 0.1; // Increase rage multiplier by 10% every 5 levels
    }
    increaseExpCapacity(); // increase exp cap for every level up
}

void Berserker::reset()
{
    currentRageMultiplier = rageMultiplier; // Reset rage multiplier after battle
    health = maxHealth;                     // Reset health to max
    currMana = maxMana;                     // Reset mana to max
}

void Berserker::displayInfo() const
{
    Character::displayInfo(); // Call the base class displayInfo
    std::cout << "Rage Multiplier: " << rageMultiplier << std::endl;
    std::cout << "Current Rage Multiplier: " << currentRageMultiplier << std::endl;
}

