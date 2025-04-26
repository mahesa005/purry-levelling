#include "../Unit.hpp"

class Minion : public Unit {
protected:
int turnsLeft; // Number of turns left for the minion to attack

public:
    Minion(int intelligence, int duration, int atkDamage); // accepts parameters that effect summonDuration and attack damage
    ~Minion() override;
    void attack(Unit& target) override;
    int getTurnsLeft() const { return turnsLeft; } // Getter for turnsLeft
    void setTurnsLeft(int turns) { turnsLeft = turns; } // Setter for turnsLeft
};   