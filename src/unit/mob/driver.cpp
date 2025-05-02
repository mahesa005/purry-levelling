// #include <iostream>
// #include <vector>
// #include "../../../include/unit/mob/Mob.hpp"
// #include "../../../include/unit/mob/BossMob.hpp"

// int main() {
//     // Create some Skills and Effects to test
//     Skill acidicCorrosion("Acidic Corrosion", 20, 0, 30, 1, nullptr);
//     Skill sneakyStab("Sneaky Stab", 20, 0, 30, 1, nullptr);
//     Skill boneShard("Bone Shard", 20, 0, 30, 1, nullptr);
//     Skill brutalStrike("Brutal Strike", 20, 0, 30, 1, nullptr);

//     std::vector<Skill> mobSkills = {acidicCorrosion};
//     std::vector<Effect*> effects;  // Assuming effects are not needed for now

//     // Create instances of Mob
//     Slime slime(10);  // Level 10
//     Goblin goblin(15);  // Level 15
//     Skeleton skeleton(20);  // Level 20
//     Orc orc(25);  // Level 25

//     // Create instances of BossMob
//     Ogre ogre(30);  // Level 30
//     DarkKnight darkKnight(35);  // Level 35
//     DemonLord demonLord(40);  // Level 40
//     Lich lich(45);  // Level 45

//     // Test rageEffect() method (specific to Mob)
//     slime.rageEffect(slime);
//     goblin.rageEffect(goblin);

//     // Test turn() method (each mob takes an action based on probability)
//     slime.turn(goblin);
//     goblin.turn(skeleton);
//     skeleton.turn(orc);
//     orc.turn(slime);

//     // Test Mob's useSkill method (note: this requires an active skill)
//     slime.useSkill(&acidicCorrosion, orc);  // Using skill on Orc
//     goblin.useSkill(&sneakyStab, skeleton);  // Using skill on Skeleton
//     skeleton.useSkill(&boneShard, ogre);  // Using skill on Ogre
//     orc.useSkill(&brutalStrike, demonLord);  // Using skill on DemonLord

//     // Test BossMob's specialized methods (if any)
//     ogre.turn(skeleton);  // BossMob turn method
//     darkKnight.turn(goblin);  // BossMob turn method
//     demonLord.turn(slime);  // BossMob turn method
//     lich.turn(orc);  // BossMob turn method

//     // Output health of all mobs and bosses after actions
//     std::cout << "Slime health: " << slime.getHealth() << std::endl;
//     std::cout << "Goblin health: " << goblin.getHealth() << std::endl;
//     std::cout << "Skeleton health: " << skeleton.getHealth() << std::endl;
//     std::cout << "Orc health: " << orc.getHealth() << std::endl;

//     std::cout << "Ogre health: " << ogre.getHealth() << std::endl;
//     std::cout << "DarkKnight health: " << darkKnight.getHealth() << std::endl;
//     std::cout << "DemonLord health: " << demonLord.getHealth() << std::endl;
//     std::cout << "Lich health: " << lich.getHealth() << std::endl;

//     return 0;
// }
