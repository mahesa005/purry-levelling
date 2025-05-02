#ifndef BERSERKER_HPP
#define BERSERKER_HPP

#include "Character.hpp"

class Berserker : public Character {

private:
    float rageMultiplier; // Berserker specific attributes
    float currentRageMultiplier; // Current rage multiplier
public:
    // constructors
    Berserker(std::string name);

    ~Berserker() final override;

    // setter and getter for rageMultiplier and currentRageMultiplier
    void setRageMultiplier(float multiplier);
    float getRageMultiplier();

    void setCurrentRageMultiplier(float multiplier) { currentRageMultiplier = multiplier; } // Setter for currentRageMultiplier
    float getCurrentRageMultiplier() const { return currentRageMultiplier; } // Getter for currentRageMultiplier


    // berserkerTakeDamage
    void attack(Unit& target) override;

    // berserkerLevelUp
    void levelUp() override;

    // berserkerReset
    void reset();

    // berserker display info
    void displayInfo() const override;
};

#endif

