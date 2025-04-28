#ifndef _EFFECT_HPP
#define _EFFECT_HPP

#include <iostream>
#include <string>

#include "../unit/Unit.hpp"
#include "../unit/character/Berserker.hpp"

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
    bool operator==(const Effect &other) const;       // Compare two effects for equality
    string getName() const;                           // Get the name of the effect
    string getDescription() const;                    // Get the description of the effect
    int getDuration() const;                          // Get the duration of the effect
    int getRemainingDuration() const;                 // Get the remaining duration of the effect
    void setDuration(int duration);                   // Set the duration of the effect
    void setRemainingDuration(int remainingDuration); // Set the remaining duration of the effect
    void setName(string name);                        // Set the name of the effect
    void setDescription(string description);          // Set the description of the effect

    virtual void apply(Unit &target, Unit &source) = 0;  // Apply the effect to the target
    virtual void remove(Unit &target, Unit &source) = 0; // Remove the effect from the target
    void displayEffect();                                // Display the effect details
};

/*characters effect*/
class healByStrength : public Effect // menambahkan nyawa berdasarkan strength punya fighter
{
public:
    healByStrength();
    ~healByStrength();

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class magicDamagebyIntelligence : public Effect // menambahkan magic damage berdasarkan intelligence punya mage
{
public:
    magicDamagebyIntelligence();
    ~magicDamagebyIntelligence();

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class lifeStealbyIntelligence : public Effect // menambahkan nyawa berdasarkan intelligence punya necromancer
{
public:
    lifeStealbyIntelligence();
    ~lifeStealbyIntelligence();
    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class increaseMultiplier : public Effect // menambahkan multiplier damage berdasarkan level punya berseker
{
public:
    increaseMultiplier();
    ~increaseMultiplier();

    void apply(Unit &target, Unit &source) override;

    void remove(Unit &target, Unit &source) override;
};

/*Mobs effect*/
class acidicCorosion : public Effect // Slime menyemburkan cairan asam pekat ke target
{
public:
    acidicCorosion();
    ~acidicCorosion();

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class sneakyStab : public Effect // memberikan damage 2x dari attack biasa. punya goblin
{
public:
    sneakyStab();
    ~sneakyStab();

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class boneShard : public Effect //  pemain menerima damage fisik sedikit lebih besar dari serangan berikutnya.
{
public:
    boneShard();
    ~boneShard();

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class brutalStrike : public Effect //  Orc mengayunkan senjatanya dengan sekuat tenaga ke arah pemain. Serangan ini memberikan damage fisik yang signifikan (1.5x attack biasa) dalam satu pukulan kuat dan berpeluang 0.5 untuk memberikan stun selama 1 turn sehingga Orc akan menjalankan turn kembali.
{
public:
    brutalStrike();
    ~brutalStrike();

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class pulverize : public Effect // memiliki peluang tinggi (0.9 effect chance) untuk menyebabkan efek stun selama 1 turn.
{
public:
    pulverize();
    ~pulverize();

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class soulSiphon : public Effect // memberikan damage 2x dari attack biasa. punya vampire
{
public:
    soulSiphon();
    ~soulSiphon();

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class infernalCurse : public Effect // mengurangi attack power dan defense power pemain untuk durasi yang cukup lama (5 turn), membuatnya lebih rentan. Apabila musuh masih terkena effect dari skill ini, menggunakan skill yang sama hanya akan memperbarui durasi effect (kembali menjadi 5 turn)
{
public:
    infernalCurse();
    ~infernalCurse();

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

class witheringTouch : public Effect // Serangan ini memberikan damage sihir gelap secara terus-menerus (menggunakan INT) selama 4 turn dan juga mengurangi mana pemain.

{
public:
    witheringTouch();
    ~witheringTouch();

    void apply(Unit &target, Unit &source) override;
    void remove(Unit &target, Unit &source) override;
};

#endif
