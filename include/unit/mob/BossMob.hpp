#ifndef BOSS_MOB_HPP
#define BOSS_MOB_HPP
#include "Mob.hpp"
#include <string>
#include <vector>
#include "skill/Skill.hpp"
#include "effect/Effect.hpp"

class BossMob : public Mob {
    protected :
        bool rageUsed;

    public :
        BossMob();
        BossMob( // user defined constructor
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
            int ExpDrop,
            bool rageUsed
        );
        virtual ~BossMob();

        virtual void attack(Unit& target) = 0;
        bool isRageActive();
        void activeRage();

};

// ======================= BOSS MOBS =======================

class Ogre : public BossMob {
    protected :


    public :
        Ogre();
        Ogre( // user defined constructor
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
            int ExpDrop,
            bool rageUsed
        );
        ~Ogre();

        void attack(Unit& target) override;


};

class DarkKnight : public BossMob {
    protected :


    public :
        DarkKnight();
        DarkKnight( // user defined constructor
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
            int ExpDrop,
            bool rageUsed
        );
        ~DarkKnight();

        void attack(Unit& target) override;


};

class DemonLord : public BossMob {
    protected :
        

    public :
        DemonLord();
        DemonLord( // user defined constructor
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
            int ExpDrop,
            bool rageUsed
        );
        ~DemonLord();

        void attack(Unit& target) override;

};

class Lich : public BossMob {
    protected :


    public :
        Lich();
        Lich( // user defined constructor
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
            int ExpDrop,
            bool rageUsed
        );
        ~Lich();

        void attack(Unit& target) override;

};



#endif