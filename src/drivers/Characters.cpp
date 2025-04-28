#include <iostream>
#include <vector>
#include "../../include/unit/character/Assassin.hpp"
#include "../../include/skill/Skill.hpp"
#include "../../include/effect/Effect.hpp"

int main() {
    // Creating an Assassin object
    Assassin assassin("Shadow");

    // Print initial stats
    std::cout << "Assassin " << assassin.getName() << " created with the following stats:" << std::endl;
    std::cout << "Health: " << assassin.getHealth() << " / " << assassin.getMaxHealth() << std::endl;
    std::cout << "Mana: " << assassin.getCurrMana() << " / " << assassin.getMaxMana() << std::endl;
    std::cout << "Attack Damage: " << assassin.getAtkDmg() << std::endl;
    std::cout << "Critical Chance: " << assassin.getCriticalChance() * 100 << "%" << std::endl;
    std::cout << "Critical Multiplier: " << assassin.getCriticalMultiplier() << std::endl;

    // Create a target (still using the base class Unit here)
    // You need to create an object of a class that inherits from Unit, such as another Character.
    Assassin target("TargetDummy");  // You can make another Assassin or any derived class instance.
    target.setHealth(2000);          // Set a custom health value for the target

    // Assassin attacks the target
    assassin.attack(target);
    std::cout << "After attack, " << target.getName() << " health: " << target.getHealth() << std::endl;

    // Leveling up the Assassin and printing new stats
    assassin.levelUp();
    std::cout << "\nAssassin leveled up!" << std::endl;
    std::cout << "Level: " << assassin.getLevel() << std::endl;
    std::cout << "Health: " << assassin.getHealth() << " / " << assassin.getMaxHealth() << std::endl;
    std::cout << "Mana: " << assassin.getCurrMana() << " / " << assassin.getMaxMana() << std::endl;
    std::cout << "Critical Chance: " << assassin.getCriticalChance() * 100 << "%" << std::endl;
    std::cout << "Critical Multiplier: " << assassin.getCriticalMultiplier() << std::endl;

    // Simulate another attack after leveling up
    assassin.attack(target);
    std::cout << "After level-up attack, " << target.getName() << " health: " << target.getHealth() << std::endl;

    return 0;
}
