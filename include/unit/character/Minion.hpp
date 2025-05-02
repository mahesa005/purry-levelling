#pragma once
#include "../Unit.hpp"
#include "../../skill/Skill.hpp"

class Minion : public Unit {
protected:
int turnsLeft; // Number of turns left for the minion to attack

public:
    Minion(int intelligence, int duration, int atkDamage); // accepts parameters that effect summonDuration and attack damage
    ~Minion() override;
    void attack(Unit& target) override;
    int getTurnsLeft() const; // Getter for turnsLeft
    void setTurnsLeft(int turns); // Setter for turnsLeft
    void useSkill(const Skill* skill, Unit& target) override;
};
