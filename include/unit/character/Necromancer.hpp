#ifndef NECROMANCER_HPP
#define NECROMANCER_HPP

#include "Character.hpp"
#include "Minion.hpp"

/*
Need to implement:
attack -> summon anak buah, next turn anak buah memberikan damage berdasarkan intelligence
useSkill -> lifesteal nyawa musuh berdasarkan intelligence
levelUp -> menambahkan semua stat, namun intelligence paling besar
reset -> reset summon, setelah pertarungan selesai

*/

class Necromancer : public Character {
private:
    float summonChance; // Necromancer specific attributes
    bool summon; // boolean to check if summon is active
    int summonDuration; // summon duration in turns
    vector<Minion*> minions; // vector of minions

public:
    // constructors
    Necromancer(std::string name);
    
    ~Necromancer() final override;

    // setter and getter for summonChance
    void setSummonChance(float chance);
    float getSummonChance();

    // necromancerTakeDamage
    void attack(Unit& target) override;

    // necromancerLevelUp
    void levelUp() override;

    // summon minion
    void summonMinion(int intelligence, int duration, int atkDamage);

    void reset();


};



#endif