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
        float effectProbability;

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
            float effectProbability
        );
        Mob(const Mob& other);
        virtual ~Mob();

        int getMobExpDrop();
        int getMobEffectProbability();

        void setMobExpDrop(int ExpDrop);
        void setMobEffectProbability(int effectProbability);

        void rageEffect(Mob& mob);
        void useSkill(const Skill* skill, Unit& target) ;
        void turn(Unit& target);
        void levelUp(int level);

};


class Slime : public Mob {
    private:
    public:
        Slime();
        Slime( // user defined constructor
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
            float effectProbability
        );
        Slime(int level);
        ~Slime();

};

class Goblin : public Mob {
    private:

    public:
        Goblin();
        Goblin( // user defined constructor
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
            float effectProbability
        );
        Goblin(int level);
        ~Goblin();
};

class Skeleton : public Mob {
    private:

    public:
        Skeleton();
        Skeleton( // user defined constructor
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
            float effectProbability
        );
        Skeleton(int level);
        ~Skeleton();

};

class Orc : public Mob {
    private:

    public:
        Orc();
        Orc( // user defined constructor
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
            float effectProbability
        );
        Orc(int level);
        ~Orc();
    };

#endif
