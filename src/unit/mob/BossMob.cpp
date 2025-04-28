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
    int skillProbability
): Mob(name, health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop,skillProbability)
{}

BossMob::~BossMob(){}


Ogre::Ogre(int level) 
    : BossMob(
        "Ogre",             // name
        2200,               // health
        level,              // level
        2200,               // max_health
        40,                 // health_rgn
        300,                // curr_mana
        350,                // max_mana
        15,                 // mana_rgn
        350,                // atk_damage
        {},                 // skills (empty for now, will add below)
        {},                 // active_effects
        450,                // strength
        150,                // agility
        50,                 // intelligence
        300,                // ExpDrop
        0.3f                // skillProbability
    ) 
{
    // Add skills
    Effect* pulverizeEffect = new pulverize();
    Skill Pulverize("Pulverize", 100, 0, 650, 0.9, pulverizeEffect); 
    this->skills.push_back(Pulverize);

    // Print spawn message
    std::cout << "BOSSMOB " << name << " LEVEL " << level << " HAS BEEN SPAWNED!" << std::endl;

    // Level up to the specified level
    levelUp(level);
}
Ogre::~Ogre(){}


DarkKnight::DarkKnight(int level) 
    : BossMob(
        "DarkKnight",       // name
        2500,               // health
        level,              // level
        2500,               // max_health
        70,                 // health_rgn
        350,                // curr_mana
        450,                // max_mana
        25,                 // mana_rgn
        220,                // atk_damage
        {},                 // skills (empty for now, will add below)
        {},                 // active_effects
        300,                // strength
        120,                // agility
        90,                 // intelligence
        350,                // ExpDrop
        0.35f               // skillProbability
    ) 
{
    // Add skills
    Effect* soulSiphonEffect = new soulSiphon();
    Skill Soul_Siphon("Soul Siphon", 120, 0, 600, 0.8, soulSiphonEffect); 
    this->skills.push_back(Soul_Siphon);

    // Print spawn message
    std::cout << "BOSSMOB " << name << " LEVEL " << level << " HAS BEEN SPAWNED!" << std::endl;

    // Level up to the specified level
    levelUp(level);
}

DarkKnight::~DarkKnight(){}



DemonLord::DemonLord(int level) 
    : BossMob(
        "DemonLord",        // name
        2600,               // health
        level,              // level
        2600,               // max_health
        50,                 // health_rgn
        400,                // curr_mana
        500,                // max_mana
        30,                 // mana_rgn
        250,                // atk_damage
        {},                 // skills (empty for now, will add below)
        {},                 // active_effects
        400,                // strength
        150,                // agility
        120,                // intelligence
        400,                // ExpDrop
        0.15f               // skillProbability
    ) 
{
    // Add skills
    Effect* infernalCurseEffect = new infernalCurse();
    Skill Infernal_Curse("Infernal Curse", 150, 0, 700, 1, infernalCurseEffect);
    this->skills.push_back(Infernal_Curse);

    // Print spawn message
    std::cout << "BOSSMOB " << name << " LEVEL " << level << " HAS BEEN SPAWNED!" << std::endl;

    // Level up to the specified level
    levelUp(level);
}

DemonLord::~DemonLord(){}


Lich::Lich(int level) 
    : BossMob(
        "Lich",             // name
        2000,               // health
        level,              // level
        2000,               // max_health
        40,                 // health_rgn
        800,                // curr_mana
        1000,               // max_mana
        50,                 // mana_rgn
        200,                // atk_damage
        {},                 // skills (empty for now, will add below)
        {},                 // active_effects
        80,                 // strength
        90,                 // agility
        250,                // intelligence
        300,                // ExpDrop
        0.2f                // skillProbability
    ) 
{
    // Add skills
    Effect* witheringTouchEffect = new witheringTouch();
    Skill Withering_Touch("Withering Touch", 150, 0, 500, 1, witheringTouchEffect);
    this->skills.push_back(Withering_Touch);

    // Print spawn message
    std::cout << "BOSSMOB " << name << " LEVEL " << level << " HAS BEEN SPAWNED!" << std::endl;

    // Level up to the specified level
    levelUp(level);
}

Lich::~Lich(){}
