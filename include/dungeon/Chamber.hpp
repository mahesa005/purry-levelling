#ifndef _CHAMBER_HPP
#define _CHAMBER_HPP

#include <iostream>
#include <vector>
#include "../unit/Unit.hpp"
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
    Unit &player;
    vector<Mob *> enemies;
    vector<Mob *> defeatedEnemies;
    string dungeonClass;
    bool isDoubleDungeon;
    bool isBoss;

public:
    Chamber(Unit &player, string &dungeonClass, bool isBoss = false, bool isDoubleDungeon = false);
    vector<Mob *> getEnemies();
    vector<Mob *> getDefeatedEnemies();
    void startChamber();
    bool enemyLives();
    void playerTurn();
    void enemyTurn();
    bool playerLives();
    void checkDead();
    void effectsApplied();
    int getPlayerInput(int min, int max);

    ~Chamber();
};

#endif // _CHAMBER_HPP