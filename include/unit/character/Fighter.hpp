#ifndef FIGHTER_HPP
#define FIGHTER_HPP

#include "Character.hpp"

class Fighter : public Character {

private:
    float blockChance; // Fighter specific attributes

public:
    // constructors
    Fighter(std::string name);
    
    ~Fighter() final override;

    // setter and getter for blockChance
    void setBlockChance(int chance);
    float getBlockChance();

    // fighterTakeDamage
    void takeDamage(int damage) override;

    // fighterLevelUp
    void levelUp() override;

    // Fighter display info
    void displayInfo() const override;

};

#endif

