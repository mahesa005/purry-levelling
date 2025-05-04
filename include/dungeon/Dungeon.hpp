#ifndef _DUNGEON_HPP
#define _DUNGEON_HPP

#include <iostream>
#include <vector>
#include "Chamber.hpp"


using namespace std;

class Dungeon
{
protected:
    Unit &player; 
    vector<Chamber *> chambers;
    vector<Mob *> defeatedEnemies;
    string dungeonClass;
    bool isCompleted = true;
    bool isDoubleDungeon = false;
public:
    Dungeon(Unit &player, string &dungeonClass);
    ~Dungeon();
    void receipt();
    void startDungeon();
};

#endif