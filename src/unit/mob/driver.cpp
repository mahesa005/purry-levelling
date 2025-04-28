#include <iostream>
#include <vector>
#include "../../../include/unit/mob/Mob.hpp"
#include "../../../include/unit/mob/BossMob.hpp"

int main() {
    // Create instances of Mob
    Slime slime(5);
    Goblin goblin(10);
    Skeleton skeleton(15);
    Orc orc(20);

    // Create instances of BossMob
    Ogre ogre(30);
    DarkKnight darkKnight(35);
    DemonLord demonLord(40);
    Lich lich(45);

    // Display information for each Mob
    std::cout << "\n--- Mobs ---\n";
    slime.displayMob();
    goblin.displayMob();
    skeleton.displayMob();
    orc.displayMob();

    // Display information for each BossMob
    std::cout << "\n--- BossMobs ---\n";
    ogre.displayMob();
    darkKnight.displayMob();
    demonLord.displayMob();
    lich.displayMob();

    // Test level-up functionality
    std::cout << "\nLeveling up Slime to level 10...\n";
    slime.levelUp(10);
    slime.displayMob();

    // Test skills and using them
    std::cout << "\nSlime uses its skill!\n";
    slime.useSkill(&slime.getSkills()[0], goblin);

    // Test the rage effect on Slime
    std::cout << "\nSlime uses rage effect!\n";
    slime.rageEffect();
    slime.displayMob();

    // Test Mob turn behavior
    std::cout << "\nSlime's turn...\n";
    slime.turn(goblin);

    // Test BossMob turn behavior
    std::cout << "\nOgre's turn...\n";
    ogre.turn(skeleton);

    // Test skills in BossMobs
    std::cout << "\nOgre uses Pulverize skill on Skeleton!\n";
    ogre.useSkill(&ogre.getSkills()[0], skeleton);

    return 0;
}