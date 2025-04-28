#ifndef MOB_HPP
#define MOB_HPP
#include "../Unit.hpp"
#include "../../skill/Skill.hpp"
#include "../../effect/Effect.hpp"
#include "../../item/Item.hpp"
#include <vector>
#include <string>
#include <map>

class Mob : public Unit {
    protected:
        int ExpDrop;
        float skillProbability;
        float dropProbability;
        Item* itemDrop;

    public:

        Mob( // user defined constructor
            std::string name,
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
            int intelligence,
            int ExpDrop,
            float skillProbability,
            float dropProbability
        );
        virtual ~Mob();

        int getMobExpDrop();
        float getMobskillProbability();
        float getMobdropProbability();

        void setMobExpDrop(int ExpDrop);
        void setMobskillProbability(float skillProbability);
        void setMobdropProbability(float dropProbability);
        
        void displayMob() const;

        void rageEffect();
        void useSkill(const Skill* skill, Unit& target) ;
        void turn(Unit& target);
        void levelUp(int level);

};


class Slime : public Mob {
    public:
        Slime(int level);
        ~Slime();

};

class Goblin : public Mob {
    public:
        Goblin(int level);
        ~Goblin();
};

class Skeleton : public Mob {
    public:
        Skeleton(int level);
        ~Skeleton();

};

class Orc : public Mob {
    public:
        Orc(int level);
        ~Orc();
    };

#endif
