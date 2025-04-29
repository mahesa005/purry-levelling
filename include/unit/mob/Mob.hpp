<<<<<<< HEAD
#ifndef MOB_HPP
#define MOB_HPP
#include "../Unit.hpp"
#include "../../skill/Skill.hpp"
#include "../../effect/Effect.hpp"
#include <vector>
#include <string>
#include <map>

class Mob : public Unit {
    protected:
        int ExpDrop;
        float skillProbability;

    public:
        Mob();
        // Constructor hanya untuk atribut tambahan mob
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
            const std::vector<Skill>& skills,
            const std::vector<Effect*>& active_effects,
            int strength,
            int agility,
            int intelligence,
            int ExpDrop,
            float skillProbability
        );
        Mob(const Mob& other);
        virtual ~Mob();

        int getMobExpDrop();
        int getMobskillProbability();

        void setMobExpDrop(int ExpDrop);
        void setMobskillProbability(int skillProbability);
        
        void displayMob() const;

        void rageEffect(Mob& mob);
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
=======
#ifndef MOB_HPP
#define MOB_HPP
#include "../Unit.hpp"
#include "../../skill/Skill.hpp"
#include "../../effect/Effect.hpp"
#include <vector>
#include <string>
#include <map>

class Mob : public Unit {
    protected:
        int ExpDrop;
        float skillProbability;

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
            float skillProbability
        );
        virtual ~Mob();

        int getMobExpDrop();
        int getMobskillProbability();

        void setMobExpDrop(int ExpDrop);
        void setMobskillProbability(int skillProbability);
        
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
>>>>>>> eb11801580a162697ffaca35e9031421c83b0d24
