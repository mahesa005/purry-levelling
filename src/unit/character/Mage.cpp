#include <iostream>
#include <vector>
#include <string>
#include <random>

#include "../../../include/unit/character/Character.hpp"
#include "../../../include/skill/Skill.hpp"
#include "../../../include/effect/Effect.hpp"
#include "../../../include/unit/character/Mage.hpp"

Mage::Mage(std::string name)
: Character(
    name, 2000,1,2000,660,
    1500,1500,120,
    180,
    10,20,100,
    0,0,0
  )
{
    extraMana = 0.1f;
    Effect* magicDamage = new magicDamagebyIntelligence(); // Create the effect
    skills.push_back(
      Skill(
          "magicDamage",
          50,
          0,
          0,
          1.0,
          magicDamage// ← fixed
      )
  );
  std::cout << "New Mage: " << name << " has been born!" << std::endl;
}

Mage::~Mage() {}

void Mage::setExtraMana(int mana) {
    extraMana = mana;
}

int Mage::getExtraMana() {
    return extraMana;
}

void Mage::attack(Unit& target) {
    int damage = calculateBaseDamage();
    target.takeDamage(damage); 
    currMana = std::min(currMana + extraMana, maxMana);     
    std::cout << getName() << " attacks " 
              << target.getName() << " for " 
              << damage << " damage\n";
    if (currMana != maxMana) {
        std::cout << getName() << " gains " 
                  << extraMana << " mana\n";
    }
    else {
        std::cout << getName() << " is at max mana\n";
    }
}

void Mage::levelUp() {
    level += 1;
    maxHealth += 100;
    healthRgn += 40;
    maxMana += 150;
    manaRgn += 15;
    atkDamage += 10;
    strength += 1;
    agility += 2;
    intelligence += 6; // Intelligence gets the most increase
    mastery += 3;
    if (level % 5 == 0) {
        extraMana += 4;
    }
    else {
        extraMana += 2;   
    }
    increaseExpCapacity(); // increase exp cap for every level up
}

void Mage::displayInfo() const {
    Character::displayInfo(); // Call the base class displayInfo
    std::cout << "Extra Mana: " << extraMana << std::endl;  
}