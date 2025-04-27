#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include "../Unit.hpp"

class Character : public Unit {

protected:
    // atributes
    int exp;
    int mastery;
    int gold;

public:
    // Constructors
    Character(
        std::string name,
        int health,
        int level,
        int max_health,
        int health_rgn,
        int curr_mana,
        int max_mana,
        int mana_rgn,
        int atk_damage,
        const std::vector<Skill>& skills,
        const std::vector<Effect*> active_effects,
        int strength,
        int agility,
        int intelligence,
        int exp,
        int mastery,
        int gold
    );

    ~Character() override;

    // getters & setters for exp, mastery, gold
    int getCharacterExp() const;
    int getCharacterMastery() const;
    int getCharacterGold() const;

    void setCharacterExp(int expAmount);
    void setCharacterMastery(int masteryAmount);
    void setCharacterGold(int goldAmount);

    // adders and removers
    void addCharacterExp(int expAmount);
    void addCharacterMastery(int masteryAmount);
    void addCharacterGold(int goldAmount);

    void removeCharacterMastery(int masteryAmount);
    void removeCharacterGold(int goldAmount);
 
    // level up method (unique implementation for every character type)
    virtual void levelUp() = 0;

    // useSkill method (unique implementation for every character type)
    void useSkill(const Skill*, Unit& target);

    // virtual attack method
    virtual void attack(Unit& target) override;

    // reset health and mana to their max values relative to each max_ attr
    virtual void resetHealthMana();

};

#endif