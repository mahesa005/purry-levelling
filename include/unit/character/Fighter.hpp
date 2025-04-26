#ifndef FIGHTER_HPP
#define FIGHTER_HPP

/*
Have to implement:
1. attack
2. takeDamage
3. useSkill
4. levelUp

- takeDamage -> ada blockChance terhadap attack yang masuk
- useSkill -> menambahkan nyawa berdasarkan strength
- levelUp -> menambahkan semua stat, namun strength paling besar


*/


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
    int getBlockChance();

    // fighterTakeDamage
    void takeDamage(int damage) override;

    // fighterLevelUp
    void levelUp() override;

};

#endif

