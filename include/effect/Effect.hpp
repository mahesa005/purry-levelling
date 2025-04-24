#ifndef _EFFECT_HPP
#define _EFFECT_HPP

#include <iostream>
#include <string>

#include "../unit/Unit.hpp"

using namespace std;

class Effect
{

private:
    string name;
    string description;
    int duration;
    int remainingDuration;

public:
    Effect();
    Effect(string name, string description, int duration);
    ~Effect();
    Effect(const Effect &other);
    Effect &operator=(const Effect &other);
    bool operator==(const Effect &other) const; // Compare two effects for equality

    virtual void apply(Unit &target) = 0;  // Apply the effect to the target
    virtual void remove(Unit &target) = 0; // Remove the effect from the target
    void displayEffect();                  // Display the effect details
};

class healByStrength : public Effect // menambahkan nyawa berdasarkan strength punya fighter
{

public:
    healByStrength();
    ~healByStrength();

    void apply(Unit &target) override;

    void remove(Unit &target) override;
};

class magicDamagebyIntelligence : public Effect // menambahkan magic damage berdasarkan intelligence punya mage
{
public:
    magicDamagebyIntelligence();
    ~magicDamagebyIntelligence();

    void apply(Unit &target) override;

    void remove(Unit &target) override;
};

class lifeStealbyIntelligence : public Effect // menambahkan nyawa berdasarkan intelligence punya necromancer
{
public:
    lifeStealbyIntelligence();
    ~lifeStealbyIntelligence();

    void apply(Unit &target) override;

    void remove(Unit &target) override;
};

class increaseMultiplier : public Effect // menambahkan multiplier damage berdasarkan level
{
public:
    increaseMultiplier();
    ~increaseMultiplier();

    void apply(Unit &target) override;

    void remove(Unit &target) override;
};

#endif
