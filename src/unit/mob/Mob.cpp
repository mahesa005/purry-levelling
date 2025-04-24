#include "../../include/unit/mob/Mob.hpp" // Adjusted the path based on the actual location of Mob.hpp
#include <iostream>
#include <cstdlib>
#include <ctime>

// ------------------- MOB IMPLEMENTATION -------------------


// Mob::Mob():Unit(100,1,100,100){

// }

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
    const std::vector<Effect>& active_effects,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop
) : Unit(name, health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects, strength, agility, intelligence)
{
    this->ExpDrop=ExpDrop;
}

Mob::~Mob(){}

void Mob::rageEffect(Mob& mob) {
    mob.strength = mob.strength * 1.5;
    mob.agility = mob.agility * 1.5;
    mob.intelligence = mob.intelligence * 1.5;
}

Slime::Slime(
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
    const std::vector<Effect>& active_effects,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop
    ) : Mob ("Slime", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects, strength, agility, intelligence, ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Acidic_Corrosion("Acidic Corrosion", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Heal); 
    this->skills.push_back(Acidic_Corrosion);

}
Slime::~Slime(){}


Goblin::Goblin(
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
    const std::vector<Effect>& active_effects,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop
    ) : Mob ("Goblin", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects, strength, agility, intelligence,ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Sneaky_Stab("Sneaky Stab", 20 , 0 , 30 , 1, nullptr);
    this->skills.push_back(Heal); 
    this->skills.push_back(Sneaky_Stab);

}

Goblin::~Goblin(){}



Skeleton::Skeleton(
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
    const std::vector<Effect>& active_effects,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop
    ) : Mob ("Skeleton", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Bone_Shard("Bone Shard", 20 , 0 , 30 , 1, nullptr);
    this->skills.push_back(Heal);  
    this->skills.push_back(Bone_Shard);

}

Skeleton::~Skeleton(){}


Orc::Orc(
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
    const std::vector<Effect>& active_effects,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop
    ) : Mob ("Orc", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Brutal_Strike("Brutal Strike", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Heal); 
    this->skills.push_back(Brutal_Strike);
}

Orc::~Orc(){}
