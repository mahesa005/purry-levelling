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

    virtual void apply(Unit &target, Unit &source) = 0;
    virtual void remove(Unit &target, Unit &source) = 0;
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
    void remove(Unit &target, Unit &source) override;
};

class magicDamagebyIntelligence : public Effect
{
public:
    magicDamagebyIntelligence();
    ~magicDamagebyIntelligence();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class lifeStealbyIntelligence : public Effect
{
public:
    lifeStealbyIntelligence();
    ~lifeStealbyIntelligence();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class increaseMultiplier : public Effect
{
public:
    increaseMultiplier();
    ~increaseMultiplier();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

/* mobs effect */
class acidicCorosion : public Effect
{
public:
    acidicCorosion();
    ~acidicCorosion();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class sneakyStab : public Effect
{
public:
    sneakyStab();
    ~sneakyStab();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class boneShard : public Effect
{
public:
    boneShard();
    ~boneShard();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class brutalStrike : public Effect
{
public:
    brutalStrike();
    ~brutalStrike();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class pulverize : public Effect
{
public:
    pulverize();
    ~pulverize();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class soulSiphon : public Effect
{
public:
    soulSiphon();
    ~soulSiphon();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class infernalCurse : public Effect
{
public:
    infernalCurse();
    ~infernalCurse();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class witheringTouch : public Effect
{
public:
    witheringTouch();
    ~witheringTouch();
    Effect *clone() const override;

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

#endif