<<<<<<< HEAD
#ifndef _CHAMBER_HPP
#define _CHAMBER_HPP

#include <iostream>
#include <vector>
#include "../unit/character/Assassin.hpp"
#include "../unit/character/Berserker.hpp"
#include "../unit/character/Fighter.hpp"
#include "../unit/character/Mage.hpp"
#include "../unit/character/Minion.hpp"
#include "../unit/character/Necromancer.hpp"
#include "../unit/mob/Mob.hpp"

using namespace std;

class Chamber
{
protected:
    Unit *player;          // Pointer to the unit in the chamber
    vector<Mob *> enemies; 
public:
};

=======
#ifndef _CHAMBER_HPP
#define _CHAMBER_HPP

#include <iostream>
#include <vector>
#include "../unit/character/Assassin.hpp"
#include "../unit/character/Berserker.hpp"
#include "../unit/character/Fighter.hpp"
#include "../unit/character/Mage.hpp"
#include "../unit/character/Minion.hpp"
#include "../unit/character/Necromancer.hpp"
#include "../unit/mob/Mob.hpp"
#include "../unit/mob/BossMob.hpp"

using namespace std;

class Chamber
{
protected:
    Unit *player;          // Pointer to the unit in the chamber
    vector<Mob *> enemies;
    string dungeonClass;
    bool isBoss; // Flag to indicate if the chamber has a boss

public:
    Chamber(Unit *player, string &dungeonClass, bool isBoss = false);
    void startChamber();
    bool enemyLives();
    bool playerLives();
    ~Chamber();

};

>>>>>>> eb11801580a162697ffaca35e9031421c83b0d24
#endif // _CHAMBER_HPP