#ifndef MAGE_HPP
#define MAGE_HPP

#include "Character.hpp"

class Mage : public Character {

private:
     // mage specific attributes
     int extraMana; // extra mana for mage

public:
    // constructors
    Mage(std::string name);
    
    ~Mage() final override;

    // setter and getter for extraMana
    void setExtraMana(int mana);
    int getExtraMana();

    // mageTakeDamage
    void attack(Unit& target) override;

    // mageLevelUp
    void levelUp() override;

    // Mage display info
    void displayInfo() const override;
};

#endif

