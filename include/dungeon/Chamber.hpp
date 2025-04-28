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

#endif // _CHAMBER_HPP