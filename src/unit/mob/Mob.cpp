#include "../../../include/unit/mob/Mob.hpp" // Adjusted the path based on the actual location of Mob.hpp
#include "../../../include/utils/Rng.hpp" 
#include "../../../include/item/Potion.hpp" // Include the header file for Potion
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream> // Include this header for std::ifstream
#include <sstream> // Include this header for std::istringstream



Mob::Mob( // user defined constructor
    std::string name,
    int health,
    int level,
    int max_health,
    int health_rgn,
    int curr_mana,
    int max_mana,
    int mana_rgn,
    int atk_damage,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop,
    float skillProbability

) : Unit(name, health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,strength, agility, intelligence)
{
    this->ExpDrop=ExpDrop;
    this->skillProbability=skillProbability;
    levelUp(level);
}

Mob::~Mob(){}

int Mob::getMobExpDrop(){
    return ExpDrop;
}
float Mob::getMobskillProbability(){
    return skillProbability;
}

void Mob::setMobExpDrop(int ExpDrop){
    this->ExpDrop=ExpDrop;
}
void Mob::setMobskillProbability(float skillProbability){
    this->skillProbability=skillProbability;
}

void Mob::rageEffect() {
    health = health * 1.5;
    maxHealth = maxHealth * 1.5;
    healthRgn = healthRgn * 1.5;
    currMana = currMana * 1.5;
    maxMana = maxMana * 1.5;
    manaRgn = manaRgn * 1.5;
    atkDamage = atkDamage * 1.5;
    strength = strength * 1.5;
    agility = agility * 1.5;
    intelligence = intelligence * 1.5;
}

void Mob::useSkill(const Skill* skill, Unit& target) {
    if (currMana < skill->getManaCost()) {
        std::cout << "Not enough mana to use " << skill->getName() << std::endl;
        return;
    }

    currMana -= skill->getManaCost();
    std::cout << name << " uses " << skill->getName() << " on " << target.getName() << std::endl;

    if (skill->getEffect() != nullptr) {
        // Generate random value between 0 and 1
        float randomValue = randomFloat01();

        if (randomValue < skill->getEffectChance()) {
            std::cout << "Effect " << skill->getEffect()->getName() << " is applied!" << std::endl;
            skill->getEffect()->apply(target, *this);
        } else {
            std::cout << "Effect " << skill->getEffect()->getName() << " failed to apply!" << std::endl;
        }
    }
    target.takeDamage(skill->getDamage());
}

void Mob::turn(Unit& target) {
    // Generate a random float between 0 and 1
    float randomValue = randomFloat01();

    if (randomValue < 0.05) {
        std::cout << name << " decides to heal itself!" << std::endl;
        heal();
    } 
    else if (randomValue < skillProbability) {
        std::cout << name << " decides to use skill " << skills[0].getName() << "!" << std::endl;
        useSkill(&skills[0], target); 
    }
    else {
        std::cout << name << " decides to attack!" << std::endl;
        attack(target);
    }
}

void Mob::levelUp(int newLevel) {
    // Set new level
    level = newLevel;

    int levelFactor = level; 

    maxHealth = maxHealth + (10 * levelFactor); 
    health = maxHealth; 
    // Increase health regeneration rate
    healthRgn = healthRgn + (2 * levelFactor);  

    // Increase mana and max mana (mana increases with level)
    maxMana = maxMana + (7 * levelFactor); 
    currMana= maxMana;

    // Increase mana regeneration rate
    manaRgn = manaRgn + (1 * levelFactor);

    // Increase attack damage (attack damage increases with level)
    atkDamage = atkDamage + (4 * levelFactor);

    // Increase strength, agility, and intelligence
    strength = strength + (2 * levelFactor); 
    agility = agility + (2 * levelFactor); 
    intelligence = intelligence + (2 * levelFactor);

    ExpDrop = ExpDrop + (10 * levelFactor); 

    for (size_t i = 0; i < skills.size(); i++) {
        skills[i].setDamage(skills[i].getDamage() + (5 * levelFactor)); // Increase skill damage
        skills[i].setManaCost(skills[i].getManaCost() + (2 * levelFactor)); // Increase mana cost
    }
}

void Mob::addLootItem(std::string itemID, float probability) {
    itemDropProbabilities[itemID] = probability;
}

void Mob::displayLootProbabilities() const {
    std::cout << "Loot Probabilities for " << name << ":\n";
    
    for (size_t i = 0; i < itemDropProbabilities.size(); ++i) {
        auto it = std::next(itemDropProbabilities.begin(), i);  // Move the iterator to the i-th element
        std::cout << "Item: " << it->first << ", Probability: " << it->second << std::endl;
    }
}

void Mob::displayInfo() const {
    displayInfo();
    std::cout << "Experience Drop: " << ExpDrop << std::endl;
}

void loadLootFromFile(const std::string& filename, std::vector<Mob*>& mobs) {
    std::ifstream file(filename);
    std::string line;

    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return;
    }

    while (std::getline(file, line)) {
        // Skip comments and empty lines
        if (line.empty() || line[0] == '#') {
            continue;
        }

        std::istringstream stream(line);
        std::string mobName, itemID;
        float probability;

        // Parse each line to extract mob name, item ID, and probability
        stream >> mobName >> itemID >> probability;

        // Find the corresponding Mob object and add the item
        for (auto& mob : mobs) {
            if (mob->getName() == mobName) {
                mob->addLootItem(itemID, probability);
            }
        }
    }

    file.close();
}

// // ==============================================================================================================================

Slime::Slime(int level) 
    : Mob(
        "Slime",            // name
        600,                // health
        level,              // level
        600,                // max_health
        20,                 // health_rgn
        300,                // curr_mana
        350,                // max_mana
        30,                 // mana_rgn
        60,                // atk_damage
        10,                 // strength
        60,                // agility
        30,                 // intelligence
        100,                // ExpDrop
        0.2f                // skillProbability

    ) 
{
    // Add skills
    Effect* acidicCorrosionEffect = new acidicCorosion();
    Skill Acidic_Corrosion("Acidic Corrosion", 50, 0, 200, 1, acidicCorrosionEffect);
    this->skills.push_back(Acidic_Corrosion);

    std::vector<std::string> potionEffects = {"Health_Regeneration"};
    Potion manaPotion("MNP", "Mana_Potion", "C", 0.0, potionEffects);
    
    // Print spawn message
    std::cout << name << " level " << level << " has been spawned!" << std::endl;

    // Level up to the specified level
    levelUp(level);
}

Slime::~Slime(){}


Goblin::Goblin(int level) 
    : Mob(
        "Goblin",           // name
        650,                // health
        level,              // level
        650,                // max_health
        25,                 // health_rgn
        150,                // curr_mana
        200,                // max_mana
        15,                 // mana_rgn
        70,                // atk_damage
        40,                // strength
        20,                 // agility
        10,                 // intelligence
        150,                // ExpDrop
        0.2f                // skillProbability

    ) 
{
    // Add skills
    Effect* sneakyStabEffect = new sneakyStab();
    Skill Sneaky_Stab("Sneaky Stab", 60, 0, 250 ,1, sneakyStabEffect); 
    this->skills.push_back(Sneaky_Stab);

    // Print spawn message
    std::cout << name << " level " << level << " has been spawned!" << std::endl;

    // Level up to the specified level
    levelUp(level);
}

Goblin::~Goblin(){}

Skeleton::Skeleton(int level) 
    : Mob(
        "Skeleton",         // name
        500,                // health
        level,              // level
        500,                // max_health
        10,                 // health_rgn
        250,                // curr_mana
        300,                // max_mana
        20,                 // mana_rgn
        80,                // atk_damage
        30,                 // strength
        10,                 // agility
        60,                // intelligence
        120,                // ExpDrop
        0.25f               // skillProbability

    ) 
{
    // Add skills
    Effect* boneShardEffect = new boneShard();
    Skill Bone_Shard("Bone Shard", 80, 0, 350, 1, boneShardEffect); 
    this->skills.push_back(Bone_Shard);

    // Print spawn message
    std::cout << name << " level " << level << " has been spawned!" << std::endl;

    // Level up to the specified level
    levelUp(level);
}

Skeleton::~Skeleton(){}

Orc::Orc(int level) 
    : Mob(
        "Orc",              // name
        800,               // health
        level,              // level
        800,               // max_health
        35,                 // health_rgn
        100,                // curr_mana
        150,                // max_mana
        10,                 // mana_rgn
        65,                // atk_damage
        40,                // strength
        20,                 // agility
        30,                 // intelligence
        200,                // ExpDrop
        0.15f               // skillProbability

    ) 
{
    // Add skills
    Effect* brutalStrikeEffect = new brutalStrike();
    Skill Brutal_Strike("Brutal Strike", 70, 0, 370, 0.5, brutalStrikeEffect);
    this->skills.push_back(Brutal_Strike);

    // Print spawn message
    std::cout << name << " level " << level << " has been spawned!" << std::endl;

    // Level up to the specified level
    levelUp(level);
}

Orc::~Orc(){}
