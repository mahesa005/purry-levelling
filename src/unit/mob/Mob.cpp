#include "../../../include/unit/mob/Mob.hpp" // Adjusted the path based on the actual location of Mob.hpp
#include "../../../include/Rng.hpp" 
#include <iostream>
#include <cstdlib>
#include <ctime>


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
    const std::vector<Skill>& skills,
    const std::vector<Effect*>& active_effects,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop,
    float effectProbability
) : Unit(name, health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects, strength, agility, intelligence)
{
    this->ExpDrop=ExpDrop;
    this->effectProbability=effectProbability;
}

Mob::~Mob(){}

int Mob::getMobExpDrop(){
    return ExpDrop;
}
int Mob::getMobEffectProbability(){
    return effectProbability;
}

void Mob::setMobExpDrop(int ExpDrop){
    this->ExpDrop=ExpDrop;
}
void Mob::setMobEffectProbability(int effectProbability){
    this->effectProbability=effectProbability;
}

void Mob::rageEffect(Mob& mob) {
    mob.strength = mob.strength * 1.5;
    mob.agility = mob.agility * 1.5;
    mob.intelligence = mob.intelligence * 1.5;
}

void Mob::levelUp(int newLevel) {
    if (newLevel > 100) {
        std::cout << name << " cannot level up beyond level 100!" << std::endl;
        return; // Prevent leveling up if level exceeds 100
    }

    // Set new level
    level = newLevel;

    int levelFactor = level; 

    health = 100 + (10 * levelFactor); 
    maxHealth = 100 + (15 * levelFactor); 

    // Increase health regeneration rate
    healthRgn = 100 + (2 * levelFactor);  

    // Increase mana and max mana (mana increases with level)
    currMana = 100 + (5 * levelFactor); 
    maxMana = 100 + (7 * levelFactor); 

    // Increase mana regeneration rate
    manaRgn = 100 + (1 * levelFactor);

    // Increase attack damage (attack damage increases with level)
    atkDamage = 100 + (4 * levelFactor);

    // Increase strength, agility, and intelligence
    strength = 100 + (2 * levelFactor); 
    agility = 100 + (2 * levelFactor); 
    intelligence = 100 + (2 * levelFactor);

    ExpDrop = 100 + (10 * levelFactor); 

    std::cout << name << " leveled up to level " << level << "!" << std::endl;
    std::cout << "Health: " << health << " / " << maxHealth << std::endl;
    std::cout << "Mana: " << currMana << " / " << maxMana << std::endl;
    std::cout << "Attack Damage: " << atkDamage << std::endl;
    std::cout << "Strength: " << strength << ", Agility: " << agility << ", Intelligence: " << intelligence << std::endl;
    std::cout << "Experience Drop Rate: " << ExpDrop << std::endl;
}




// void Mob::useSkill(const Skill* skill, Unit& target) {
//     if (currMana < skill->getManaCost()) {
//         std::cout << "Not enough mana to use " << skill->getName() << std::endl;
//         return;
//     }
//     currMana -= skill->getManaCost();
//     std::cout << name << " uses " << skill->getName() << " on " << target.getName() << std::endl;
//     if (skill->getEffect() != nullptr) {
//         skill->getEffect()->apply(target);
//         target.takeDamage(skill->getDamage());
//     }
// }

void Mob::turn(Unit& target) {
    // Generate a random float between 0 and 1
    float randomValue = randomFloat01();

    if (randomValue < 0.05) {
        std::cout << name << " decides to heal itself!" << std::endl;
        heal();
    } 
    else if (randomValue < effectProbability) {
        std::cout << name << " decides to use skill " << skills[0].getName() << "!" << std::endl;
        useSkill(&skills[0], target); 
    }
    else {
        std::cout << name << " decides to attack!" << std::endl;
        attack(target);
    }
}

Slime::Slime(
    int health,
    int level,
    int max_health,
    int health_rgn,
    int curr_mana,
    int max_mana,
    int mana_rgn,
    int atk_damage,
    const std::vector<Skill>& skills,
    const std::vector<Effect*>& active_effects,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop,
    float effectProbability
    ) : Mob ("Slime", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects, strength, agility, intelligence, ExpDrop, 0.2)
{
    Skill Acidic_Corrosion("Acidic Corrosion", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Acidic_Corrosion);

}

Slime::Slime(int level){
    name ="Slime";
    health=0;
    this->level=level;
    maxHealth =0;
    healthRgn=0;
    currMana=0;
    maxMana=0;
    manaRgn=0;
    atkDamage=0;
    strength=0;
    agility=0;
    intelligence=0;
    effectProbability=0.2;
    Skill Acidic_Corrosion("Acidic Corrosion", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Acidic_Corrosion);

}

Slime::~Slime(){}

Goblin::Goblin(
    int health,
    int level,
    int max_health,
    int health_rgn,
    int curr_mana,
    int max_mana,
    int mana_rgn,
    int atk_damage,
    const std::vector<Skill>& skills,
    const std::vector<Effect*>& active_effects,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop,
    float effectProbability
    ) : Mob ("Goblin", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects, strength, agility, intelligence,ExpDrop,0.2)
{
    Skill Sneaky_Stab("Sneaky Stab", 20 , 0 , 30 , 1, nullptr);
    this->skills.push_back(Sneaky_Stab);

}

Goblin::Goblin(int level){
    name ="Goblin";
    health=0;
    this->level=level;
    maxHealth =0;
    healthRgn=0;
    currMana=0;
    maxMana=0;
    manaRgn=0;
    atkDamage=0;
    strength=0;
    agility=0;
    intelligence=0;
    effectProbability=0.2;
    Skill Sneaky_Stab("Sneaky Stab", 20 , 0 , 30 , 1, nullptr);
    this->skills.push_back(Sneaky_Stab);
}

Goblin::~Goblin(){}


Skeleton::Skeleton(
    int health,
    int level,
    int max_health,
    int health_rgn,
    int curr_mana,
    int max_mana,
    int mana_rgn,
    int atk_damage,
    const std::vector<Skill>& skills,
    const std::vector<Effect*>& active_effects,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop,
    float effectProbability
    ) : Mob ("Skeleton", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop,0.25)
{
    Skill Bone_Shard("Bone Shard", 20 , 0 , 30 , 1, nullptr);
    this->skills.push_back(Bone_Shard);

}
Skeleton::Skeleton(int level){
    name ="Skeleton";
    health=0;
    this->level=level;
    maxHealth =0;
    healthRgn=0;
    currMana=0;
    maxMana=0;
    manaRgn=0;
    atkDamage=0;
    strength=0;
    agility=0;
    intelligence=0;
    effectProbability=0.25;
    Skill Bone_Shard("Bone Shard", 20 , 0 , 30 , 1, nullptr);
    this->skills.push_back(Bone_Shard);

}
Skeleton::~Skeleton(){}


Orc::Orc(
    int health,
    int level,
    int max_health,
    int health_rgn,
    int curr_mana,
    int max_mana,
    int mana_rgn,
    int atk_damage,
    const std::vector<Skill>& skills,
    const std::vector<Effect*>& active_effects,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop,
    float effectProbability
    ) : Mob ("Orc", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop,0.15)
{
    Skill Brutal_Strike("Brutal Strike", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Brutal_Strike);
}

Orc::Orc(int level){
    name ="Orc";
    health=0;
    this->level=level;
    maxHealth =0;
    healthRgn=0;
    currMana=0;
    maxMana=0;
    manaRgn=0;
    atkDamage=0;
    strength=0;
    agility=0;
    intelligence=0;
    effectProbability=0.15;
    Skill Brutal_Strike("Brutal Strike", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Brutal_Strike);

}

Orc::~Orc(){}
