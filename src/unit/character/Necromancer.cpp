#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <algorithm>

#include "../../../include/utils/Rng.hpp" 
#include "../../../include/unit/character/Character.hpp"
#include "../../../include/skill/Skill.hpp"
#include "../../../include/effect/Effect.hpp"
#include "../../../include/unit/character/Necromancer.hpp"
#include "../../../include/unit/character/Minion.hpp"

Necromancer::Necromancer(std::string name)
  : Character(
      name,            // name
      2200,            // health
      1,               // level
      2200,            // max_health
      65,              // health_rgn
      1300,            // curr_mana
      1300,            // max_mana
      100,             // mana_rgn
      200,             // atk_damage
      20,              // strength
      30,              // agility
      90,             // intelligence
      0,               // exp
      0,               // mastery
      0                // gold
    )
{
    summonChance = 0.1;         // 0.1 chance to summon a minion
    summon = false;            // summon is not active at the start
    summonDuration = 1;        // summon lasts for 1 turn by default
    minions = {};
    
    Effect* lifeSteal = new lifeStealbyIntelligence(); // Create the effect
    skills.push_back(Skill(   
        "Life Steal",
        50,
        0,
        0,
        1.0,
        lifeSteal 
    )); 
    std::cout << "New Necromancer: " << name << " has been born!" << std::endl;
}

Necromancer::~Necromancer() {}

void Necromancer::setSummonChance(float chance) {
    summonChance = chance;
}

float Necromancer::getSummonChance() {
    return summonChance;
}

void Necromancer::summonMinion(int intelligence, int duration, int atkDamage) {
    // Create a new minion and add it to the active effects
    Minion* minion = new Minion(intelligence, duration, atkDamage);
    minions.push_back(minion); // Add the minion to the vector of minions
    summon = true; // Summon is active
    minion->setTurnsLeft(duration); // Set the duration for the minion
    std::cout << getName() << " summons a minion!\n";
}

void Necromancer::resetSummon() { // reset summon
    // Reset the summon state
    summon = false;
    for (auto& minion : minions) {
        delete minion; // Clean up the minion
    }
    minions.clear(); // Clear the vector of minions
}



void Necromancer::attack(Unit& target) {
    int damage = calculateBaseDamage();
    if (!summon) {
        float chance = randomFloat01(); // rng [0.0, 1.0)
        if (chance < summonChance) {
            summon = true; // Summon a minion
            summonMinion(intelligence, summonDuration, damage);
            target.takeDamage(damage); // Call the base class attack method
            std::cout << getName() << " attacks "  // attack as normal
                      << target.getName() << " for " 
                      << damage << " damage\n";
        } else {
            std::cout << getName() << " attacks " 
                      << target.getName() << " for " 
                      << damage << " damage\n";
            target.takeDamage(damage); // Call the base class attack method
        }
    }
    else if (summon) {
            // Attack with each minion, decrement its timer:
            for (auto* m : minions) {
                m->attack(target);
                m->setTurnsLeft(m->getTurnsLeft() - 1);
            }
           // If *any* minion has expired, blow them all away via resetSummon()
            bool anyExpired = std::any_of(
                minions.begin(), minions.end(),
                [](Minion* m){ return m->getTurnsLeft() <= 0; }
            );
            if (anyExpired) {
                resetSummon();       // deletes every Minion* and clears the vector
            }
            //reset summon state
            if (minions.empty()) {
                summon = false;
            }            
        std::cout << getName() << " attacks " 
                  << target.getName() << " for " 
                  << damage << " damage\n";
        }   
    }

void Necromancer::levelUp() {
    level += 1;
    maxHealth += 110;
    healthRgn += 6;
    maxMana += 130;
    manaRgn += 12;
    atkDamage += 12;
    agility += 2;
    strength += 2;
    intelligence += 6; // Intelligence gets the most increase
    mastery += 3;
    if (level % 5 == 0) {
        summonChance += 0.05; // Increase summon chance by 5% every 5 levels
    }
    if (level % 7 == 0) {
        summonDuration += 1; // Increase summon duration by 1 turn every 7 levels
    }
    increaseExpCapacity(); // increase exp cap for every level up
}

void Necromancer::reset() {
    // Reset the summon state
    summon = false;
    for (auto& minion : minions) {
        delete minion; // Clean up the minion
    }
    minions.clear(); // Clear the vector of minions

    health = maxHealth; // Reset health to max
    currMana = maxMana; // Reset mana to max
}

void Necromancer::displayInfo() const {
    Character::displayInfo(); // Call the base class displayInfo
    std::cout << "Summon Chance: " << summonChance * 100 << "%" << std::endl;
    std::cout << "Summon Active: " << (summon ? "Yes" : "No") << std::endl;
    std::cout << "Number of Minions: " << minions.size() << std::endl;
}