#include <iostream>
#include <vector>
#include <string>
#include <random>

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
      85,              // health_rgn
      300,             // curr_mana
      300,             // max_mana
      15,              // mana_rgn
      260,             // atk_damage
      {},              // skills (start empty)
      {},              // active_effects (start empty)
      100,             // strength
      10,              // agility
      30,              // intelligence
      0,               // exp
      0,               // mastery
      0                // gold
    )
{
    blockChance = 0.1; // 10% chance to block incoming attacks
    skills.push_back(Skill( // add the skill to the skills vector
        "Second Wind",
        50,
        0,
        0,
        1.0,
        new healByStrength()
    )); 
}

Fighter::~Fighter() {}

void Fighter::setBlockChance(int chance) {
    blockChance = chance;
}

int Fighter::getBlockChance() {
    return blockChance;
}

void Fighter::takeDamage(int damage) {
    // static engine + distribution so you only seed once
    static std::random_device rd;
    static std::mt19937       gen(rd());
    static std::uniform_real_distribution<float> dist(0.0f, 1.0f);

    float roll = dist(gen);                 // [0.0, 1.0)
    if (roll < blockChance) {               // blockChance range = 0.0–1.0
        std::cout << getName() << " blocked the attack! ("
                  << roll << " < " << blockChance << ")\n";
    } else {
        Unit::takeDamage(damage);
    }
}

void Fighter:: levelUp() {
    level += 1;
    maxHealth += 200;
    healthRgn += 10;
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
}

