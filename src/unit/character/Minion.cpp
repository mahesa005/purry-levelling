#include <iostream>
#include <vector>
#include <string>

#include "../../../include/unit/character/Character.hpp"
#include "../../../include/unit/character/Minion.hpp"

std::string minionName = "Minion";
// ctor: intelligence, duration (# of turns), atkDamage base
Minion::Minion(int intelligence, int duration, int atkDamage)
  : Unit(
      minionName,                    // name
      100,                           // health
      1,                             // level
      100,                           // max_health
      10,                            // health_rgn
      0,                             // curr_mana
      0,                             // max_mana
      0,                             // mana_rgn
      static_cast<int>(               // atk_damage
        atkDamage * (intelligence / 100.0f)
      ),
      {},                            // skills (start empty)
      {},                            // active_effects (start empty)
      5,                             // strength
      5,                             // agility
      intelligence                   // intelligence
    ),
    turnsLeft(duration)              // initialize your own member
{
    // optional debug
    std::cout << getName() << " summoned for " 
              << turnsLeft << " turns.\n";
}

Minion::~Minion() {
    // clean-up if needed
}

void Minion::attack(Unit& target) {
    int dmg = getAtkDmg();
    std::cout << getName() << " hits " 
              << target.getName() 
              << " for " << dmg << " dmg\n";
    target.takeDamage(dmg);
}

int Minion::getTurnsLeft() const {
    return turnsLeft;
}

void Minion::setTurnsLeft(int turns) {
    turnsLeft = turns;
}

void useSkill(const Skill* skill, Unit& target) {
    // Minions don't use skills
    std::cout << "Minion cannot use skills.\n" << std::endl;
}