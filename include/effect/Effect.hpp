#ifndef _EFFECT_HPP
#define _EFFECT_HPP

#include <iostream>
#include <string>

class Unit;

using namespace std;

class Effect
{
protected:
    string name;
    string description;
    bool buff;
    int duration;
    int remainingDuration;

public:
    Effect();
    Effect(string name, string description, int duration);
    virtual ~Effect();
    Effect(const Effect &other);
    Effect &operator=(const Effect &other);
    bool operator==(const Effect &other) const;
    virtual Effect *clone() const = 0; // Pure virtual clone
    string getName() const;
    string getDescription() const;
    int getDuration() const;
    int getRemainingDuration() const;
    void setDuration(int duration);
    void setRemainingDuration(int remainingDuration);
    void setName(string name);
    void setDescription(string description);

    virtual void apply(Unit &target, Unit &source);
    virtual void apply(Unit &target);
    virtual void remove(Unit &target) = 0;
    void displayEffect();
};

/* characters effect */
class healByStrength : public Effect
{
public:
    healByStrength();
    ~healByStrength();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class magicDamagebyIntelligence : public Effect
{
public:
    magicDamagebyIntelligence();
    ~magicDamagebyIntelligence();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class lifeStealbyIntelligence : public Effect
{
public:
    lifeStealbyIntelligence();
    ~lifeStealbyIntelligence();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class increaseMultiplier : public Effect
{
public:
    increaseMultiplier();
    ~increaseMultiplier();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

/* mobs effect */
class acidicCorosion : public Effect
{
public:
    acidicCorosion();
    ~acidicCorosion();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class sneakyStab : public Effect
{
public:
    sneakyStab();
    ~sneakyStab();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class boneShard : public Effect
{
public:
    boneShard();
    ~boneShard();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class brutalStrike : public Effect
{
public:
    brutalStrike();
    ~brutalStrike();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class pulverize : public Effect
{
public:
    pulverize();
    ~pulverize();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class soulSiphon : public Effect
{
public:
    soulSiphon();
    ~soulSiphon();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class infernalCurse : public Effect
{
public:
    infernalCurse();
    ~infernalCurse();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class witheringTouch : public Effect
{
public:
    witheringTouch();
    ~witheringTouch();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class detoxification : public Effect
{

public:
    detoxification(); // menghilangkan semua efek negatif
    ~detoxification();
    Effect *clone() const override;
    void apply(Unit &target) override;

    void remove(Unit &target) override;
};

class dragonsFear : public Effect // mengurangi 50% damage selama 3 turn
{
public:
    dragonsFear();
    ~dragonsFear();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class manaShield : public Effect // meningkatkan defense 50% selama 3 turn, mengurangi mana 20% setiap turn
{
public:
    manaShield();
    ~manaShield();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target) override;
};

class frostBurn : public Effect // Serangan memiliki 30% chance memicu salah satu efek acak: Burn atau Freeze
{
public:
    frostBurn();
    ~frostBurn();
    Effect *clone() const override;

    void apply(Unit &target) override;
    void remove(Unit &target) override;
};

class eternalLife : public Effect //+5% regenerasi HP & MP setiap turn
{
public:
    eternalLife();
    ~eternalLife();
    Effect *clone() const override;

    void apply(Unit &target) override;
    void remove(Unit &target) override;
};

class tearsOfTheMoon : public Effect //+30% health regen
{
public:
    tearsOfTheMoon();
    ~tearsOfTheMoon();
    Effect *clone() const override;

    void apply(Unit &target) override;
    void remove(Unit &target) override;
};

class sebastiansLuckyTooth : public Effect // give 1 chance to revive
{
public:
    sebastiansLuckyTooth();
    ~sebastiansLuckyTooth();
    Effect *clone() const override;

    void apply(Unit &target) override;
    void remove(Unit &target) override;
};

class kenanRizz : public Effect // debuff every stats of the enemy for 4 turn
{
public:
    kenanRizz();
    ~kenanRizz();
    Effect *clone() const override;

    void apply(Unit &target) override;
    void remove(Unit &target) override;
};

#endif