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

Character::