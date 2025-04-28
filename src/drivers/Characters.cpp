#include <iostream>
#include <vector>
#include "../../include/unit/character/Assassin.hpp"
#include "../../include/unit/character/Berserker.hpp"
#include "../../include/unit/character/Fighter.hpp"
#include "../../include/unit/character/Mage.hpp"
#include "../../include/unit/character/Necromancer.hpp"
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

    // Create a target (using another Assassin)
    Assassin target("TargetDummy");
    target.setHealth(2000);          // Set a custom health value for the target

    // Leveling up the Assassin and printing new stats
    assassin.levelUp();
    std::cout << "\nAssassin leveled up!" << std::endl;
    std::cout << "Level: " << assassin.getLevel() << std::endl;
    std::cout << "Health: " << assassin.getHealth() << " / " << assassin.getMaxHealth() << std::endl;
    std::cout << "Mana: " << assassin.getCurrMana() << " / " << assassin.getMaxMana() << std::endl;
    std::cout << "Critical Chance: " << assassin.getCriticalChance() * 100 << "%" << std::endl;
    std::cout << "Critical Multiplier: " << assassin.getCriticalMultiplier() << std::endl;

    // Now creating a Berserker object
    Berserker berserker("Rage");

    // Print initial stats of the Berserker
    std::cout << "\nBerserker " << berserker.getName() << " created with the following stats:" << std::endl;
    std::cout << "Health: " << berserker.getHealth() << " / " << berserker.getMaxHealth() << std::endl;
    std::cout << "Mana: " << berserker.getCurrMana() << " / " << berserker.getMaxMana() << std::endl;
    std::cout << "Attack Damage: " << berserker.getAtkDmg() << std::endl;
    std::cout << "Rage Multiplier: " << berserker.getRageMultiplier() << std::endl;

    // Create a target for Berserker (can use same target object)
    Berserker targetBerserker("TargetDummyBerserker");
    targetBerserker.setHealth(2500);  // Set a custom health value for the target Berserker

    // Berserker uses skill and then attacks the target
    berserker.useSkill(&berserker.getSkills().front(), targetBerserker);  // Using the skill
    std::cout << "After attack, " << targetBerserker.getName() << " health: " << targetBerserker.getHealth() << std::endl;

    // Leveling up the Berserker and printing new stats
    berserker.levelUp();
    std::cout << "\nBerserker leveled up!" << std::endl;
    std::cout << "Level: " << berserker.getLevel() << std::endl;
    std::cout << "Health: " << berserker.getHealth() << " / " << berserker.getMaxHealth() << std::endl;
    std::cout << "Mana: " << berserker.getCurrMana() << " / " << berserker.getMaxMana() << std::endl;
    std::cout << "Rage Multiplier: " << berserker.getRageMultiplier() << std::endl;

    // Simulate another attack after leveling up
    berserker.useSkill(&berserker.getSkills().front(), targetBerserker);  // Use skill again after leveling up
    berserker.attack(targetBerserker);  // Attack after using skill
    std::cout << "After-multiplier attack, " << targetBerserker.getName() << " health: " << targetBerserker.getHealth() << std::endl;
    std::cout << "After level-up attack, " << targetBerserker.getName() << " health: " << targetBerserker.getHealth() << std::endl;

    // Now creating a Fighter object
    Fighter fighter("Warrior");

    // Print initial stats of the Fighter
    std::cout << "\nFighter " << fighter.getName() << " created with the following stats:" << std::endl;
    std::cout << "Health: " << fighter.getHealth() << " / " << fighter.getMaxHealth() << std::endl;
    std::cout << "Mana: " << fighter.getCurrMana() << " / " << fighter.getMaxMana() << std::endl;
    std::cout << "Attack Damage: " << fighter.getAtkDmg() << std::endl;
    std::cout << "Block Chance: " << fighter.getBlockChance() * 100 << "%" << std::endl;

    // Create a target for Fighter (can use same target object)
    Fighter targetFighter("TargetDummyFighter");
    targetFighter.setHealth(2800);  // Set a custom health value for the target Fighter

    // Fighter uses skill and then attacks the target
    fighter.useSkill(&fighter.getSkills().front(), targetFighter);  // Using the skill
    std::cout << "After attack, " << targetFighter.getName() << " health: " << targetFighter.getHealth() << std::endl;

    // Leveling up the Fighter and printing new stats
    fighter.levelUp();
    fighter.reset();
    std::cout << "\nFighter leveled up!" << std::endl;
    std::cout << "Level: " << fighter.getLevel() << std::endl;
    std::cout << "Health: " << fighter.getHealth() << " / " << fighter.getMaxHealth() << std::endl;
    std::cout << "Mana: " << fighter.getCurrMana() << " / " << fighter.getMaxMana() << std::endl;
    std::cout << "Block Chance: " << fighter.getBlockChance() * 100 << "%" << std::endl;

    // Simulate another attack after leveling up
    fighter.useSkill(&fighter.getSkills().front(), targetFighter);  // Use skill again after leveling up
    std::cout << "After level-up attack, " << targetFighter.getName() << " health: " << targetFighter.getHealth() << std::endl;

    // Now creating a Mage object
    Mage mage("Wizard");

    // Print initial stats of the Mage
    std::cout << "\nMage " << mage.getName() << " created with the following stats:" << std::endl;
    std::cout << "Health: " << mage.getHealth() << " / " << mage.getMaxHealth() << std::endl;
    std::cout << "Mana: " << mage.getCurrMana() << " / " << mage.getMaxMana() << std::endl;
    std::cout << "Attack Damage: " << mage.getAtkDmg() << std::endl;
    std::cout << "Extra Mana: " << mage.getExtraMana() << std::endl;

    // Create a target for Mage (can use same target object)
    Mage targetMage("TargetDummyMage");
    targetMage.setHealth(2600);  // Set a custom health value for the target Mage

    // Mage uses skill and then attacks the target
    mage.useSkill(&mage.getSkills().front(), targetMage);  // Using the skill
    std::cout << "After attack, " << targetMage.getName() << " health: " << targetMage.getHealth() << std::endl;

    // Leveling up the Mage and printing new stats
    mage.levelUp();
    std::cout << "\nMage leveled up!" << std::endl;
    std::cout << "Level: " << mage.getLevel() << std::endl;
    std::cout << "Health: " << mage.getHealth() << " / " << mage.getMaxHealth() << std::endl;
    std::cout << "Mana: " << mage.getCurrMana() << " / " << mage.getMaxMana() << std::endl;
    std::cout << "Extra Mana: " << mage.getExtraMana() << std::endl;

    // Simulate another attack after leveling up
    mage.useSkill(&mage.getSkills().front(), targetMage);  // Use skill again after leveling up
    std::cout << "After level-up attack, " << targetMage.getName() << " health: " << targetMage.getHealth() << std::endl;

    // Now creating a Necromancer object
    Necromancer necromancer("Necro");

    // Print initial stats of the Necromancer
    std::cout << "\nNecromancer " << necromancer.getName() << " created with the following stats:" << std::endl;
    std::cout << "Health: " << necromancer.getHealth() << " / " << necromancer.getMaxHealth() << std::endl;
    std::cout << "Mana: " << necromancer.getCurrMana() << " / " << necromancer.getMaxMana() << std::endl;
    std::cout << "Attack Damage: " << necromancer.getAtkDmg() << std::endl;
    std::cout << "Summon Chance: " << necromancer.getSummonChance() * 100 << "%" << std::endl;

    // Create a target for Necromancer (can use same target object)
    Necromancer targetNecromancer("TargetDummyNecro");
    targetNecromancer.setHealth(2400);  // Set a custom health value for the target Necromancer

    // Necromancer uses skill and then attacks the target
    necromancer.useSkill(&necromancer.getSkills().front(), targetNecromancer);  // Using the skill
    std::cout << "After attack, " << targetNecromancer.getName() << " health: " << targetNecromancer.getHealth() << std::endl;

    // Leveling up the Necromancer and printing new stats
    necromancer.levelUp();
    std::cout << "\nNecromancer leveled up!" << std::endl;
    std::cout << "Level: " << necromancer.getLevel() << std::endl;
    std::cout << "Health: " << necromancer.getHealth() << " / " << necromancer.getMaxHealth() << std::endl;
    std::cout << "Mana: " << necromancer.getCurrMana() << " / " << necromancer.getMaxMana() << std::endl;
    std::cout << "Summon Chance: " << necromancer.getSummonChance() * 100 << "%" << std::endl;

    // Simulate another attack after leveling up
    necromancer.useSkill(&necromancer.getSkills().front(), targetNecromancer);  // Use skill again after leveling up
    std::cout << "After level-up attack, " << targetNecromancer.getName() << " health: " << targetNecromancer.getHealth() << std::endl;

    return 0;
}
