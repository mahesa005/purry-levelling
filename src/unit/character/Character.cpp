#include "../../../include/unit/character/Character.hpp"

Character::Character(
        std::string& name,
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
) : Unit(
        name,
        health,
        level,
        max_health,
        health_rgn,
        curr_mana,
        max_mana,
        mana_rgn,
        atk_damage,
        skills,
        active_effects,
        strength,
        agility,
        intelligence
),
exp(exp), mastery(mastery), gold(gold)
{}

Character::~Character(){};

int Character::getCharacterExp() const {
    return exp;
}
int Character::getCharacterMastery() const {
    return mastery;
}
int Character::getCharacterGold() const {
    return gold;
}

void Character::setCharacterExp(int expAmount) {
    exp = expAmount;
}
void Character::setCharacterMastery(int masteryAmount) {
    mastery = masteryAmount;
}
void Character::setCharacterGold(int goldAmount) {
    gold = goldAmount;
}

void Character::addCharacterExp(int expAmount) {
    exp += expAmount;
}
void Character::addCharacterMastery(int masteryAmount) {
    mastery += masteryAmount;
}
void Character::addCharacterGold(int goldAmount) {
    gold += goldAmount;
}

void Character::removeCharacterMastery(int masteryAmount) {
    mastery -= masteryAmount;
    if (mastery < 0) {
        mastery = 0;
    }
}
void Character::removeCharacterGold(int goldAmount) {
    gold -= goldAmount;
    if (gold < 0) {
        gold = 0;
    }
}