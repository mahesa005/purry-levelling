#ifndef MOB_HPP
#define MOB_HPP
#include "../Unit.hpp"
#include "../skill/Skill.hpp"
#include "../effect/Effect.hpp"
#include <vector>
#include <string>
#include <map>

class Mob : public Unit {
    protected:
        int ExpDrop;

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
            const std::vector<Effect>& active_effec22ts,
            int ExpDrop
        );
        Mob(const Mob& other);
        virtual ~Mob();

        virtual void attack(Unit& target) = 0;

};

// ======================= BASIC MOBS =======================

class Slime : public Mob {
    private:
        double acidicDamageMultiplier;

    public:
        Slime();
        Slime( // user defined constructor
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
            const std::vector<Effect>& active_effects,
            int ExpDrop
        );
        ~Slime();

        void attack(Unit& target) override;

};

class Goblin : public Mob {
    private:
        double criticalMultiplier;

    public:
        Goblin();
        Goblin( // user defined constructor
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
            const std::vector<Effect>& active_effects,
            int ExpDrop
        );
        ~Goblin();

        void attack(Unit& target) override;
};

class Skeleton : public Mob {
    private:
        double brittleMultiplier;

    public:
        Skeleton();
        Skeleton( // user defined constructor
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
            const std::vector<Effect>& active_effects,
            int ExpDrop
        );
        ~Skeleton();

        void attack(Unit& target) override;
};

class Orc : public Mob {
    private:
        double brutalMultiplier;
        double stunChance;

    public:
        Orc();
        Orc( // user defined constructor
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
            const std::vector<Effect>& active_effects,
            int ExpDrop
        );
        ~Orc();

        void attack(Unit& target) override;
    };

#endif
