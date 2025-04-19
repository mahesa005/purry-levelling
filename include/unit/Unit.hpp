#ifndef UNIT_HPP
#define UNIT_HPP
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include "Skill.hpp"

using namespace std;

class Unit {
protected:
    string name;
    int health;
    int max_health;
    int health_rgn;
    int curr_mana;
    int max_mana;
    int mana_rgn;
    int atk_dmg;
    vector<Skill>* skills;
    map<string, int>* active_effects;
    





    


}

#endif