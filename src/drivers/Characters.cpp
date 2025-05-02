// #include <iostream>
// #include <vector>
// #include "../../include/unit/character/Assassin.hpp"
// #include "../../include/unit/character/Berserker.hpp"
// #include "../../include/unit/character/Fighter.hpp"
// #include "../../include/unit/character/Mage.hpp"
// #include "../../include/unit/character/Necromancer.hpp"
// #include "../../include/skill/Skill.hpp"
// #include "../../include/effect/Effect.hpp"

// /*
// Run: 
// g++ -o main src/unit/character/Assassin.cpp src/unit/character/Character.cpp src/skill/Skill.cpp src/effect/Effect.cpp src/drivers/Characters.cpp src/unit/Unit.cpp src/unit/character/Berserker.cpp src/unit/character/Fighter.cpp src/unit/character/Mage.cpp src/unit/character/Necromancer.cpp src/unit/character/Minion.cpp
// */

// int main() {
//     // Creating an Assassin object
//     Assassin assassin("Shadow");

//     // Print initial stats
//     assassin.displayInfo();

//     // Create a target (using another Assassin)
//     Assassin target("TargetDummy");
//     target.setHealth(2000);          // Set a custom health value for the target

//     std::cout << "Initial Exp Capacity: " << assassin.getExpCapacity() << std::endl;

//     // Leveling up the Assassin and printing new stats
//     assassin.levelUp();
//     assassin.displayInfo();

//     // Print expCapacity after leveling up for Assassin
//     std::cout << "New Exp Capacity after level up: " << assassin.getExpCapacity() << std::endl;

//     std::cout << "Assassin attacking target..." << std::endl;
//     assassin.attack(target);  // Attack the target
//     std::cout << "After attack, " << target.getName() << " health: " << target.getHealth() << std::endl;

//     // Now creating a Berserker object
//     Berserker berserker("Rage");

//     // Print initial stats of the Berserker
//     berserker.displayInfo();

//     // Create a target for Berserker (can use same target object)
//     Berserker targetBerserker("TargetDummyBerserker");
//     targetBerserker.setHealth(2500);  // Set a custom health value for the target Berserker

//     // Berserker uses skill and then attacks the target
//     berserker.useSkill(&berserker.getSkills().front(), targetBerserker);  // Using the skill
//     std::cout << "After attack, " << targetBerserker.getName() << " health: " << targetBerserker.getHealth() << std::endl;

//     std::cout << "Initial Exp Capacity: " << berserker.getExpCapacity() << std::endl;

//     // Leveling up the Berserker and printing new stats
//     berserker.addCharacterExp(1000);
//     berserker.displayInfo();

//     // Simulate another attack after leveling up
//     berserker.useSkill(&berserker.getSkills().front(), targetBerserker);  // Use skill again after leveling up
//     berserker.attack(targetBerserker);  // Attack after using skill
//     std::cout << "After-multiplier attack, " << targetBerserker.getName() << " health: " << targetBerserker.getHealth() << std::endl;
//     std::cout << "After level-up attack, " << targetBerserker.getName() << " health: " << targetBerserker.getHealth() << std::endl;

//     // Now creating a Fighter object
//     Fighter fighter("Warrior");

//     // Print initial stats of the Fighter
//     fighter.displayInfo();

//     // Create a target for Fighter (can use same target object)
//     Fighter targetFighter("TargetDummyFighter");
//     targetFighter.setHealth(2800);  // Set a custom health value for the target Fighter

//     // Fighter uses skill and then attacks the target
//     fighter.useSkill(&fighter.getSkills().front(), targetFighter);  // Using the skill
//     std::cout << "After attack, " << targetFighter.getName() << " health: " << targetFighter.getHealth() << std::endl;

//     // Leveling up the Fighter and printing new stats
//     fighter.levelUp();
//     fighter.reset();
//     fighter.displayInfo();

//     // Simulate another attack after leveling up
//     fighter.useSkill(&fighter.getSkills().front(), targetFighter);  // Use skill again after leveling up
//     std::cout << "After level-up attack, " << targetFighter.getName() << " health: " << targetFighter.getHealth() << std::endl;

//     // Now creating a Mage object
//     Mage mage("Wizard");

//     // Print initial stats of the Mage
//     mage.displayInfo();

//     // Create a target for Mage (can use same target object)
//     Mage targetMage("TargetDummyMage");
//     targetMage.setHealth(2600);  // Set a custom health value for the target Mage

//     // Mage uses skill and then attacks the target
//     mage.useSkill(&mage.getSkills().front(), targetMage);  // Using the skill
//     std::cout << "After attack, " << targetMage.getName() << " health: " << targetMage.getHealth() << std::endl;

//     // Leveling up the Mage and printing new stats
//     mage.levelUp();
//     mage.displayInfo();

//     // Simulate another attack after leveling up
//     mage.useSkill(&mage.getSkills().front(), targetMage);  // Use skill again after leveling up
//     std::cout << "After level-up attack, " << targetMage.getName() << " health: " << targetMage.getHealth() << std::endl;

//     // Now creating a Necromancer object
//     Necromancer necromancer("Necro");

//     // Print initial stats of the Necromancer
//     necromancer.displayInfo();

//     // Create a target for Necromancer (can use same target object)
//     Necromancer targetNecromancer("TargetDummyNecro");
//     targetNecromancer.setHealth(2400);  // Set a custom health value for the target Necromancer

//     // Necromancer uses skill and then attacks the target
//     necromancer.useSkill(&necromancer.getSkills().front(), targetNecromancer);  // Using the skill
//     std::cout << "After attack, " << targetNecromancer.getName() << " health: " << targetNecromancer.getHealth() << std::endl;

//     // Leveling up the Necromancer and printing new stats
//     necromancer.levelUp();
//     necromancer.displayInfo();

//     // Simulate another attack after leveling up
//     necromancer.useSkill(&necromancer.getSkills().front(), targetNecromancer);  // Use skill again after leveling up
//     std::cout << "After level-up attack, " << targetNecromancer.getName() << " health: " << targetNecromancer.getHealth() << std::endl;

//     return 0;
// }
