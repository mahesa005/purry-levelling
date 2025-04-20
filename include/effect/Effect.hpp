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

    void apply(Unit unit);  // Apply the effect to the target
    void remove(Unit unit); // Remove the effect from the target
    void displayEffect();   // Display the effect details
};

#endif
