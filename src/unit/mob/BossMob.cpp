#include "../../../include/unit/mob/BossMob.hpp" // Adjusted the path based on the actual location of Mob.hpp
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
    const std::vector<Effect*>& active_effects,
    int strength,
    int agility,
    int intelligence,
    int ExpDrop,
    int effectProbability
): Mob(name, health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop,effectProbability)
{}

BossMob::~BossMob(){}

// bool BossMob::isRageActive(){
//     return rageUsed;
// }

// void BossMob::activeRage(){
//     rageUsed = true;
// }

Ogre::Ogre(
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
    int effectProbability
    ) : BossMob ("Ogre", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop, 0.3)
{
    Skill Pulverize("Pulverize", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Pulverize);

}

Ogre::Ogre(int level){
    name ="Ogre";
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
    effectProbability=0.3;
    Skill Pulverize("Pulverize", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Pulverize);

}

Ogre::~Ogre(){}

DarkKnight::DarkKnight(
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
    int effectProbability
    ) : BossMob ("DarkKnight", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop, 0.35)
{
    Skill Soul_Siphon("Soul Siphon", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Soul_Siphon);

}

DarkKnight::DarkKnight(int level){
    name ="DarkKnight";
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
    effectProbability=0.35;
    Skill Soul_Siphon("Soul Siphon", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Soul_Siphon);

}

DarkKnight::~DarkKnight(){}



DemonLord::DemonLord(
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
    int effectProbability
    ) : BossMob ("DemonLord", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop,0.15)
{
    Skill Infernal_Curse("Infernal Curse", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Infernal_Curse);
}

DemonLord::DemonLord(int level){
    name ="DemonLord";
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
    Skill Infernal_Curse("Infernal Curse", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Infernal_Curse);

}

DemonLord::~DemonLord(){}


Lich::Lich(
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
    int effectProbability
    ) : BossMob ("Lich", health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop,0.2)
{
    Skill Withering_Touch("Withering Touch", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Withering_Touch);
}

Lich::Lich(int level){
    name ="Lich";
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
    Skill Withering_Touch("Withering Touch", 20 , 0 , 30 , 1, nullptr); 
    this->skills.push_back(Withering_Touch);

}

Lich::~Lich(){}
