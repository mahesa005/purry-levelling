#ifndef UNIT_HPP
#define UNIT_HPP
#include <string>
#include <vector>
#include <map>
#include "../skill/Skill.hpp"

class Unit { // Basic class for all living entities in the purry levelling game
protected:
    // Attributes of a unit
    std::string name;
    int health;
    int level;
    int maxHealth;
    int healthRgn;
    int currMana;
    int maxMana;
    int manaRgn;
    int atkDamage;
    std::vector<Skill> skills; // skills that a unit has (can be > 1)
    std::vector<Effect*> activeEffects; // effects that are active on a unit
    int defense;

    // stats
    int strength;
    int agility;
    int intelligence;

    // state
    bool isStunned;

public:
    Unit(           // user defined constructor
            std::string &name,
            int health,
            int level,
            int max_health,
            int health_rgn,
            int curr_mana,
            int max_mana,
            int mana_rgn,
            int atk_damage,
            int strength,
            int agility,
            int intelligence);

    Unit(const Unit &other); // copy constructor

    virtual ~Unit();

    // set & getter functions for unit's attributes
    void setName(const std::string &name);

    const std::string &getName() const;

    int getHealth() const;
    void setHealth(int health);

    int getHealthRgn() const;
    void setHealthRgn(int healthRgn);

    int getMaxHealth() const;
    void setMaxHealth(int maxHealth);

    int getCurrMana() const;
    void setCurrMana(int mana);

    int getMaxMana() const;
    void setMaxMana(int maxMana);

    int getManaRgn() const;
    void setManaRgn(int manaRgn);

    int getAtkDmg() const;
    void setAtkDmg(int atkDamage);

    const std::vector<Skill> &getSkills() const;
    const Skill &getSkill(Skill &skill) const;

    void addSkill(Skill &skill);
    void removeSkill(Skill &skill);

    const std::vector<Effect *> getActiveEffects() const;
    const Effect *getEffect(Effect *effect);

    void addActiveEffect(Effect *effect);
    void removeActiveEffect(Effect *effect);

    // functions for level attribute
    void setLevel(int level);
    int getLevel();
    void addLevel(int addedLevel);

    // Take damage function
    virtual void takeDamage(int damage);

    // Pure virtual attack function
    virtual void attack(Unit& target);

    // Heal and restore-mana
    void heal();

    void restoreMana();

    // Functions for stats
    void setStrength(int strengthVal);
    void setAgility(int agilityVal);
    void setIntelligence(int intelligenceVal);

    int getStrength() const;
    int getAgility() const;
    int getIntelligence() const;

    // set and get isStunned
    void setStunned(bool stunned);
    bool getStunned() const;

    // set and get defense
    void setDefense(int defenseVal);
    int getDefense() const;

    // pure virtual useSkill function
    virtual void useSkill(const Skill*, Unit& target) = 0;

    // display stats and attributes
    void virtual displayInfo() const;

    // calculate baseDamage
    int virtual calculateBaseDamage();
};

#endif