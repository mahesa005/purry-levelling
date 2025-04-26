#ifndef BOSS_MOB_HPP
#define BOSS_MOB_HPP
#include "Mob.hpp"
#include <string>
#include <vector>
#include "../../skill/Skill.hpp"
#include "../../effect/Effect.hpp"

class BossMob : public Mob {
    protected :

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
            const std::vector<Effect*>& active_effects,
            int strength,
            int agility,
            int intelligence,
            int ExpDrop,
            int effectProbability
        );
        virtual ~BossMob();

};


class Ogre : public BossMob {
    protected :


    public :
        Ogre();
        Ogre( // user defined constructor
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
            int effectProbability
        );
        Ogre(int level);
        ~Ogre();


};

class DarkKnight : public BossMob {
    protected :


    public :
        DarkKnight();
        DarkKnight( // user defined constructor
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
            int effectProbability
        );
        DarkKnight(int level);
        ~DarkKnight();


};

class DemonLord : public BossMob {
    protected :
        

    public :
        DemonLord();
        DemonLord( // user defined constructor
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
            int effectProbability
        );
        DemonLord(int level);
        ~DemonLord();

};

class Lich : public BossMob {
    protected :


    public :
        Lich();
        Lich( // user defined constructor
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
            int effectProbability
        );
        Lich(int level);
        ~Lich();

};



#endif