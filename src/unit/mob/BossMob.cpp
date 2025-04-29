<<<<<<< HEAD
// #include "../../../include/unit/mob/BossMob.hpp" // Adjusted the path based on the actual location of Mob.hpp
// #include <iostream>

// BossMob::BossMob( // user defined constructor
//     std::string name,
//     int health,
//     int level,
//     int max_health,
//     int health_rgn,
//     int curr_mana,
//     int max_mana,
//     int mana_rgn,
//     int atk_damage,
//     const std::vector<Skill>& skills,
//     const std::vector<Effect*>& active_effects,
//     int strength,
//     int agility,
//     int intelligence,
//     int ExpDrop,
//     int skillProbability
// ): Mob(name, health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,skills,active_effects,strength, agility, intelligence,ExpDrop,skillProbability)
// {}

// BossMob::~BossMob(){}


// Ogre::Ogre(int level){
//     name = "Ogre";
//     this->level = level;

//     // Focus on Attack with high health
//     health = 2500;          // Increased health for the boss to make it tougher
//     maxHealth = 2500;       // Max health equals base health
//     healthRgn = 40;         // Moderate health regeneration
//     currMana = 300;         // Low mana
//     maxMana = 350;          // Moderate max mana
//     manaRgn = 15;           // Low mana regeneration
//     atkDamage = 350;        // High attack damage
//     strength = 450;         // High strength
//     agility = 150;          // Moderate agility
//     intelligence = 50;      // Low intelligence

//     skillProbability=0.3;
//     Effect* pulverizeEffect = new pulverize();
//     Skill Pulverize("Pulverize", 20 , 0 , 30 , 1, pulverizeEffect); 
//     this->skills.push_back(Pulverize);

//     std::cout << "BOSSMOB" << name << " LEVEL " << level << " HAS BEEN SPAWNED!" << std::endl;
//     levelUp(level);

// }

// Ogre::~Ogre(){}


// DarkKnight::DarkKnight(int level){
//     name = "DarkKnight";
//     this->level = level;

//     // Focus on Health (High health and health regeneration)
//     health = 2700;          // Increased health to match the character's health
//     maxHealth = 2700;       // Max health equals base health
//     healthRgn = 70;         // High health regeneration
//     currMana = 350;         // Moderate mana
//     maxMana = 450;          // Moderate max mana
//     manaRgn = 25;           // Moderate mana regeneration
//     atkDamage = 220;        // Moderate attack damage
//     strength = 300;         // Moderate strength
//     agility = 120;          // Low agility
//     intelligence = 90;      // Low intelligence
    
//     skillProbability=0.35;
//     Effect* soulSiphonEffect = new soulSiphon();
//     Skill Soul_Siphon("Soul Siphon", 20 , 0 , 30 , 1, soulSiphonEffect); 
//     this->skills.push_back(Soul_Siphon);

//     std::cout << "BOSSMOB" << name << " LEVEL " << level << " HAS BEEN SPAWNED!" << std::endl;
//     levelUp(level);

// }

// DarkKnight::~DarkKnight(){}



// DemonLord::DemonLord(int level){
//     name = "DemonLord";
//     this->level = level;

//     // Stabilized attributes (balanced stats across health, attack, mana, etc.)
//     health = 2600;          // Moderate health for the DemonLord
//     maxHealth = 2600;       // Max health equal to base health
//     healthRgn = 50;         // Moderate health regeneration
//     currMana = 400;         // Moderate mana
//     maxMana = 500;          // Moderate max mana
//     manaRgn = 30;           // Moderate mana regeneration
//     atkDamage = 250;        // Balanced attack damage
//     strength = 400;         // Moderate strength
//     agility = 150;          // Moderate agility
//     intelligence = 120;     // Moderate intelligence for skill power

//     skillProbability=0.15;
//     Effect* infernalCurseEffect = new infernalCurse();
//     Skill Infernal_Curse("Infernal Curse", 20 , 0 , 30 , 1, infernalCurseEffect); 
//     this->skills.push_back(Infernal_Curse);

//     std::cout << "BOSSMOB" << name << " LEVEL " << level << " HAS BEEN SPAWNED!" << std::endl;
//     levelUp(level);

// }

// DemonLord::~DemonLord(){}


// Lich::Lich(int level){
//     name = "Lich";
//     this->level = level;

//     // Focus on Mana with increased health
//     health = 2000;          // Increased health for the Lich
//     maxHealth = 2000;       // Max health equals base health
//     healthRgn = 40;         // Moderate health regeneration
//     currMana = 800;         // High mana for skills
//     maxMana = 1000;         // High max mana
//     manaRgn = 50;           // High mana regeneration
//     atkDamage = 150;        // Low attack damage
//     strength = 80;          // Very low strength
//     agility = 90;           // Low agility
//     intelligence = 250;     // High intelligence for skill usage

//     skillProbability=0.2;
//     Effect* witheringTouchEffect = new witheringTouch();
//     Skill Withering_Touch("Withering Touch", 20 , 0 , 30 , 1, witheringTouchEffect); 
//     this->skills.push_back(Withering_Touch);

//     std::cout << "BOSSMOB" << name << " LEVEL " << level << " HAS BEEN SPAWNED!" << std::endl;
//     levelUp(level);

// }

// Lich::~Lich(){}
=======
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
    int strength,
    int agility,
    int intelligence,
    int ExpDrop,
    float skillProbability
): Mob(name, health, level, max_health,health_rgn,curr_mana,max_mana,mana_rgn,atk_damage,strength, agility, intelligence,ExpDrop,skillProbability)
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
>>>>>>> eb11801580a162697ffaca35e9031421c83b0d24
