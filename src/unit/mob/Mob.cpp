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
    int ExpDrop
) : Unit(name, health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects)
{
    this->ExpDrop=ExpDrop;
}

Mob::~Mob(){}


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
    int ExpDrop
    ) : Mob ("Slime", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Acidic_Corrosion("Acidic Corrosion", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Heal); 
    this->skills.push_back(Acidic_Corrosion);

}
Slime::~Slime(){}

void Slime::attack(Unit& target) {
    if (target.getHealth() > atkDamage) {
        target.takeDamage(atkDamage);
    } else {
        target.takeDamage(target.getHealth()); // Mengurangi health hingga 0
    }
}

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
    int ExpDrop
    ) : Mob ("Goblin", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Sneaky_Stab("Sneaky Stab", 20 , 0 , 30 , 1, nullptr);
    this->skills.push_back(Heal); 
    this->skills.push_back(Sneaky_Stab);

}

Goblin::~Goblin(){}

void Goblin::attack(Unit& target) {
    
}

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
    int ExpDrop
    ) : Mob ("Skeleton", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Bone_Shard("Bone Shard", 20 , 0 , 30 , 1, nullptr);
    this->skills.push_back(Heal);  
    this->skills.push_back(Bone_Shard);

}

Skeleton::~Skeleton(){}

void Skeleton::attack(Unit& target) {
    
}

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
    int ExpDrop
    ) : Mob ("Orc", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Brutal_Strike("Brutal Strike", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Heal); 
    this->skills.push_back(Brutal_Strike);
}

Orc::~Orc(){}

void Orc::attack(Unit& target) {
    
}