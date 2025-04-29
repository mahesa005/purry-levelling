// #include "../../../include/unit/mob/Mob.hpp" // Adjusted the path based on the actual location of Mob.hpp
// #include "../../../include/utils/Rng.hpp"
// #include <iostream>
// #include <cstdlib>
// #include <ctime>

// Mob::Mob( // user defined constructor
//     std::string name,
//     int health,
//     int level,
//     int max_health,
//     int health_rgn,
//     int curr_mana,
//     int max_mana,
//     int mana_rgn,
//     int atk_damage,
//     int strength,
//     int agility,
//     int intelligence,
//     int ExpDrop,
//     float skillProbability
// ) : Unit(name, health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage, strength, agility, intelligence)
// {
//     this->ExpDrop=ExpDrop;
//     this->skillProbability=skillProbability;
//     levelUp(level);
// }

// Mob::~Mob(){}

// int Mob::getMobExpDrop(){
//     return ExpDrop;
// }
// int Mob::getMobskillProbability(){
//     return skillProbability;
// }

// void Mob::setMobExpDrop(int ExpDrop){
//     this->ExpDrop=ExpDrop;
// }
// void Mob::setMobskillProbability(int skillProbability){
//     this->skillProbability=skillProbability;
// }

// void Mob::displayMob() const {
//     std::cout << "Name: " << name << std::endl;
//     std::cout << "Level: " << level << std::endl;
//     std::cout << "Health: " << health << " / " << maxHealth << std::endl;
//     std::cout << "Health Regen: " << healthRgn << std::endl;
//     std::cout << "Mana: " << currMana << " / " << maxMana << std::endl;
//     std::cout << "Mana Regen: " << manaRgn << std::endl;
//     std::cout << "Attack Damage: " << atkDamage << std::endl;
//     std::cout << "Strength: " << strength << std::endl;
//     std::cout << "Agility: " << agility << std::endl;
//     std::cout << "Intelligence: " << intelligence << std::endl;
//     std::cout << "Experience Drop: " << ExpDrop << std::endl;

//     std::cout << "Skills: ";
//     for (size_t i = 0; i < skills.size(); i++) {
//         std::cout << skills[i].getName();
//         if (i < skills.size() - 1) {
//             std::cout << ", ";
//         }
//     }
//     std::cout << std::endl;
// }

// void Mob::rageEffect() {
//     health = health * 1.5;
//     maxHealth = maxHealth * 1.5;
//     healthRgn = healthRgn * 1.5;
//     currMana = currMana * 1.5;
//     maxMana = maxMana * 1.5;
//     manaRgn = manaRgn * 1.5;
//     atkDamage = atkDamage * 1.5;
//     strength = strength * 1.5;
//     agility = agility * 1.5;
//     intelligence = intelligence * 1.5;
// }

// void Mob::useSkill(const Skill* skill, Unit& target) {
//     if (currMana < skill->getManaCost()) {
//         std::cout << "Not enough mana to use " << skill->getName() << std::endl;
//         return;
//     }

//     currMana -= skill->getManaCost();
//     std::cout << name << " uses " << skill->getName() << " on " << target.getName() << std::endl;

//     if (skill->getEffect() != nullptr) {
//         // Generate random value between 0 and 1
//         float randomValue = randomFloat01();

//         if (randomValue < skill->getEffectChance()) {
//             std::cout << "Effect " << skill->getEffect()->getName() << " is applied!" << std::endl;
//             skill->getEffect()->apply(target, *this);
//         } else {
//             std::cout << "Effect " << skill->getEffect()->getName() << " failed to apply!" << std::endl;
//         }
//     }
//     target.takeDamage(skill->getDamage());
// }

// void Mob::turn(Unit& target) {
//     // Generate a random float between 0 and 1
//     float randomValue = randomFloat01();

//     if (randomValue < 0.05) {
//         std::cout << name << " decides to heal itself!" << std::endl;
//         heal();
//     }
//     else if (randomValue < skillProbability) {
//         std::cout << name << " decides to use skill " << skills[0].getName() << "!" << std::endl;
//         useSkill(&skills[0], target);
//     }
//     else {
//         std::cout << name << " decides to attack!" << std::endl;
//         attack(target);
//     }
// }

// void Mob::levelUp(int newLevel) {
//     if (newLevel > 100) {
//         std::cout << name << " cannot level up beyond level 100!" << std::endl;
//         return; // Prevent leveling up if level exceeds 100
//     }

//     // Set new level
//     level = newLevel;

//     int levelFactor = level;

//     maxHealth = maxHealth + (10 * levelFactor);
//     health = maxHealth;
//     // Increase health regeneration rate
//     healthRgn = healthRgn + (2 * levelFactor);

//     // Increase mana and max mana (mana increases with level)
//     maxMana = maxMana + (7 * levelFactor);
//     currMana= maxMana;

//     // Increase mana regeneration rate
//     manaRgn = manaRgn + (1 * levelFactor);

//     // Increase attack damage (attack damage increases with level)
//     atkDamage = atkDamage + (4 * levelFactor);

//     // Increase strength, agility, and intelligence
//     strength = strength + (2 * levelFactor);
//     agility = agility + (2 * levelFactor);
//     intelligence = intelligence + (2 * levelFactor);

//     ExpDrop = ExpDrop + (10 * levelFactor);

//     for (size_t i = 0; i < skills.size(); i++) {
//         skills[i].setDamage(skills[i].getDamage() + (5 * levelFactor)); // Increase skill damage
//         skills[i].setManaCost(skills[i].getManaCost() + (2 * levelFactor)); // Increase mana cost
//     }
// }

// // // ==============================================================================================================================

// Slime::Slime(int level)
//     : Mob(
//         "Slime",            // name
//         600,                // health
//         level,              // level
//         600,                // max_health
//         20,                 // health_rgn
//         300,                // curr_mana
//         350,                // max_mana
//         30,                 // mana_rgn
//         120,                // atk_damage
//         50,                 // strength
//         200,                // agility
//         40,                 // intelligence
//         100,                // ExpDrop
//         0.2f                // skillProbability
//     )
// {
//     // Add skills
//     Effect* acidicCorrosionEffect = new acidicCorosion();
//     Skill Acidic_Corrosion("Acidic Corrosion", 50, 0, 200, 1, acidicCorrosionEffect);
//     this->skills.push_back(Acidic_Corrosion);

//     // Print spawn message
//     std::cout << name << " level " << level << " has been spawned!" << std::endl;

//     // Level up to the specified level
//     levelUp(level);
// }

// Slime::~Slime(){}

// Goblin::Goblin(int level)
//     : Mob(
//         "Goblin",           // name
//         650,                // health
//         level,              // level
//         650,                // max_health
//         25,                 // health_rgn
//         150,                // curr_mana
//         200,                // max_mana
//         15,                 // mana_rgn
//         200,                // atk_damage
//         200,                // strength
//         80,                 // agility
//         50,                 // intelligence
//         150,                // ExpDrop
//         0.2f                // skillProbability
//     )
// {
//     // Add skills
//     Effect* sneakyStabEffect = new sneakyStab();
//     Skill Sneaky_Stab("Sneaky Stab", 60, 0, 250 ,1, sneakyStabEffect);
//     this->skills.push_back(Sneaky_Stab);

//     // Print spawn message
//     std::cout << name << " level " << level << " has been spawned!" << std::endl;

//     // Level up to the specified level
//     levelUp(level);
// }

// Goblin::~Goblin(){}

// Skeleton::Skeleton(int level)
//     : Mob(
//         "Skeleton",         // name
//         500,                // health
//         level,              // level
//         500,                // max_health
//         10,                 // health_rgn
//         250,                // curr_mana
//         300,                // max_mana
//         20,                 // mana_rgn
//         130,                // atk_damage
//         40,                 // strength
//         80,                 // agility
//         200,                // intelligence
//         120,                // ExpDrop
//         0.25f               // skillProbability
//     )
// {
//     // Add skills
//     Effect* boneShardEffect = new boneShard();
//     Skill Bone_Shard("Bone Shard", 80, 0, 350, 1, boneShardEffect);
//     this->skills.push_back(Bone_Shard);

//     // Print spawn message
//     std::cout << name << " level " << level << " has been spawned!" << std::endl;

//     // Level up to the specified level
//     levelUp(level);
// }

// Skeleton::~Skeleton(){}

// Orc::Orc(int level)
//     : Mob(
//         "Orc",              // name
//         800,               // health
//         level,              // level
//         800,               // max_health
//         35,                 // health_rgn
//         100,                // curr_mana
//         150,                // max_mana
//         10,                 // mana_rgn
//         170,                // atk_damage
//         120,                // strength
//         50,                 // agility
//         40,                 // intelligence
//         200,                // ExpDrop
//         0.15f               // skillProbability
//     )
// {
//     // Add skills
//     Effect* brutalStrikeEffect = new brutalStrike();
//     Skill Brutal_Strike("Brutal Strike", 70, 0, 370, 0.5, brutalStrikeEffect);
//     this->skills.push_back(Brutal_Strike);

//     // Print spawn message
//     std::cout << name << " level " << level << " has been spawned!" << std::endl;

//     // Level up to the specified level
//     levelUp(level);
// }

// Orc::~Orc(){}
