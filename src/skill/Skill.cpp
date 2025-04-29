<<<<<<< HEAD
#include "../../include/skill/Skill.hpp"
#include "../../include/effect/Effect.hpp"

Skill::Skill()
    : name(""), manaCost(0), masteryCost(0), Damage(0), effectChance(0.0), effect(nullptr) {}

Skill::Skill(std::string name, int manaCost, int masteryCost, int Damage, double effectChance, Effect *effect)
    : name(name), manaCost(manaCost), masteryCost(masteryCost), Damage(Damage), effectChance(effectChance),
      effect(effect) {}

Skill::~Skill()
{
    if (effect != nullptr)
    {
        delete effect;
        effect = nullptr;
    }
}

Skill::Skill(const Skill &other)
    : name(other.name),
      manaCost(other.manaCost),
      masteryCost(other.masteryCost),
      Damage(other.Damage),
      effectChance(other.effectChance),
      effect(nullptr)
{
    if (other.effect != nullptr)
    {
        effect = other.effect->clone();
    }
}

Skill &Skill::operator=(const Skill &other)
{
    if (this != &other)
    {
        name = other.name;
        manaCost = other.manaCost;
        masteryCost = other.masteryCost;
        Damage = other.Damage;
        effectChance = other.effectChance;

        if (effect != nullptr)
        {
            delete effect;
        }
        effect = (other.effect != nullptr) ? other.effect->clone() : nullptr;
    }
    return *this;
}

int Skill::getManaCost() const
{
    return manaCost;
}

void Skill::setManaCost(int manaCost)
{
    this->manaCost = manaCost;
}

int Skill::getMasteryCost() const
{
    return masteryCost;
}

void Skill::setMasteryCost(int masteryCost)
{
    this->masteryCost = masteryCost;
}

int Skill::getDamage() const
{
    return Damage;
}

void Skill::setDamage(int Damage)
{
    this->Damage = Damage;
}

double Skill::getEffectChance() const
{
    return effectChance;
}

void Skill::setEffectChance(double effectChance)
{
    this->effectChance = effectChance;
}

Effect *Skill::getEffect() const
{
    return effect;
}

void *Skill::setEffect(Effect *effect)
{
    this->effect = effect;
    return nullptr;
}

void Skill::displaySkill()
{
    std::cout << "=====================================" << std::endl;
    std::cout << "Skill Name: " << name << std::endl;
    std::cout << "Mana Cost: " << manaCost << std::endl;
    std::cout << "Mastery Cost: " << masteryCost << std::endl;
    std::cout << "Damage: " << Damage << std::endl;
    std::cout << "Effect Chance: " << effectChance * 100.0 << "%" << std::endl;
    std::cout << "=====================================" << std::endl;
    if (effect != nullptr)
    {
        effect->displayEffect();
    }
}

bool Skill::operator==(const Skill &other) const
{
    return name == other.name && manaCost == other.manaCost && masteryCost == other.masteryCost && Damage == other.Damage && effectChance == other.effectChance;
}

string Skill::getName() const
{
    return name;
}
=======
#include "../../include/skill/Skill.hpp"
#include "../../include/effect/Effect.hpp"

Skill::Skill()
    : name(""), manaCost(0), masteryCost(0), Damage(0), effectChance(0.0), effect(nullptr) {}

Skill::Skill(std::string name, int manaCost, int masteryCost, int Damage, double effectChance, Effect *effect)
    : name(name), manaCost(manaCost), masteryCost(masteryCost), Damage(Damage), effectChance(effectChance),
      effect(effect) {}

Skill::~Skill()
{
    if (effect != nullptr)
    {
        delete effect;
        effect = nullptr;
    }
}

Skill::Skill(const Skill& other)
    : name(other.name),
      manaCost(other.manaCost),
      masteryCost(other.masteryCost),
      Damage(other.Damage),
      effectChance(other.effectChance),
      effect(nullptr)
{
    if (other.effect != nullptr) {
        effect = other.effect->clone();
    }
}

Skill &Skill::operator=(const Skill &other)
{
    if (this != &other)
    {
        name = other.name;
        manaCost = other.manaCost;
        masteryCost = other.masteryCost;
        Damage = other.Damage;
        effectChance = other.effectChance;

        if (effect != nullptr)
        {
            delete effect;
        }
        effect = (other.effect != nullptr) ? other.effect->clone() : nullptr;
    }
    return *this;
}

int Skill::getManaCost() const
{
    return manaCost;
}

void Skill::setManaCost(int manaCost)
{
    this->manaCost = manaCost;
}

int Skill::getMasteryCost() const
{
    return masteryCost;
}

void Skill::setMasteryCost(int masteryCost)
{
    this->masteryCost = masteryCost;
}

int Skill::getDamage() const
{
    return Damage;
}

void Skill::setDamage(int Damage)
{
    this->Damage = Damage;
}

double Skill::getEffectChance() const
{
    return effectChance;
}

void Skill::setEffectChance(double effectChance)
{
    this->effectChance = effectChance;
}

Effect *Skill::getEffect() const
{
    return effect;
}

void *Skill::setEffect(Effect *effect)
{
    this->effect = effect;
    return nullptr;
}

void Skill::displaySkill()
{
    std::cout << "=====================================" << std::endl;
    std::cout << "Skill Name: " << name << std::endl;
    std::cout << "Mana Cost: " << manaCost << std::endl;
    std::cout << "Mastery Cost: " << masteryCost << std::endl;
    std::cout << "Damage: " << Damage << std::endl;
    std::cout << "Effect Chance: " << effectChance * 100.0 << "%" << std::endl;
    std::cout << "=====================================" << std::endl;
    if (effect != nullptr)
    {
        effect->displayEffect();
    }
}

bool Skill::operator==(const Skill &other) const
{
    return name == other.name && manaCost == other.manaCost && masteryCost == other.masteryCost && Damage == other.Damage && effectChance == other.effectChance;
}

string Skill::getName() const
{
    return name;
}
>>>>>>> eb11801580a162697ffaca35e9031421c83b0d24
