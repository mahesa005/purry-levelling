#ifndef ASSASSIN_HPP
#define ASSASSIN_HPP

#include "Character.hpp"

class Assassin : public Character {

private:
     float criticalChance; // Assassin specific attributes
     int criticalMultiplier; // Assassin specific attributes

public:
    // constructors
    Assassin(std::string name);
    
    ~Assassin() final override;

    // setter and getter for  criticalChance and criticalMultiplier
    void setCriticalChance(int chance);
    int getCriticalChance();
    void setCriticalMultiplier(int multiplier);
    int getCriticalMultiplier();

    // assassinTakeDamage
    void takeDamage(int damage) override;

    // / assassinAttack
    void attack(Unit& target) override;

    // assassinLevelUp  
    void levelUp() override;

};

#endif

