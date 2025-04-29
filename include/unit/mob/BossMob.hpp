<<<<<<< HEAD
#ifndef BOSS_MOB_HPP
#define BOSS_MOB_HPP
#include "Mob.hpp"
#include <string>
#include <vector>
#include "../../skill/Skill.hpp"
#include "../../effect/Effect.hpp"

class BossMob : public Mob {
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
            int skillProbability
        );
        virtual ~BossMob();

};


class Ogre : public BossMob {
    public :
        Ogre();
        Ogre(int level);
        ~Ogre();


};

class DarkKnight : public BossMob {
    public :
        DarkKnight();
        DarkKnight(int level);
        ~DarkKnight();


};

class DemonLord : public BossMob {
    public :
        DemonLord();
        DemonLord(int level);
        ~DemonLord();

};

class Lich : public BossMob {
    public :
        Lich();
        Lich(int level);
        ~Lich();

};



=======
#ifndef BOSS_MOB_HPP
#define BOSS_MOB_HPP
#include "Mob.hpp"
#include <string>
#include <vector>
#include "../../skill/Skill.hpp"
#include "../../effect/Effect.hpp"

class BossMob : public Mob {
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
            int strength,
            int agility,
            int intelligence,
            int ExpDrop,
            float skillProbability
        );
        virtual ~BossMob();

};


class Ogre : public BossMob {
    public :
        Ogre();
        Ogre(int level);
        ~Ogre();


};

class DarkKnight : public BossMob {
    public :
        DarkKnight();
        DarkKnight(int level);
        ~DarkKnight();


};

class DemonLord : public BossMob {
    public :
        DemonLord();
        DemonLord(int level);
        ~DemonLord();

};

class Lich : public BossMob {
    public :
        Lich();
        Lich(int level);
        ~Lich();

};



>>>>>>> eb11801580a162697ffaca35e9031421c83b0d24
#endif