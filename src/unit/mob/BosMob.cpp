#include "../../include/unit/mob/BossMob.hpp" // Adjusted the path based on the actual location of Mob.hpp
#include <iostream>

BossMob::BossMob( // user defined constructor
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
): Mob(name, health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop)
{}

BossMob::~BossMob(){}

// bool BossMob::isRageActive(){
//     return rageUsed;
// }

// void BossMob::activeRage(){
//     rageUsed = true;
// }

Ogre::Ogre(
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
    ) : BossMob ("Ogre", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Pulverize("Pulverize", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Heal); 
    this->skills.push_back(Pulverize);

}

Ogre::~Ogre(){}

DarkKnight::DarkKnight(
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
    ) : BossMob ("DarkKnight", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Soul_Siphon("Soul Siphon", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Heal); 
    this->skills.push_back(Soul_Siphon);

}

DarkKnight::~DarkKnight(){}



DemonLord::DemonLord(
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
    ) : BossMob ("DemonLord", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Infernal_Curse("Infernal Curse", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Heal); 
    this->skills.push_back(Infernal_Curse);

}

DemonLord::~DemonLord(){}


Lich::Lich(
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
    ) : BossMob ("Lich", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop)
{
    Skill Heal("Heal", 20 , 0 , 0 , 1, nullptr);
    Skill Withering_Touch("Withering Touch", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Heal); 
    this->skills.push_back(Withering_Touch);
}

Lich::~Lich(){}
