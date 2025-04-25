#include "../../include/skill/Skill.hpp"

Skill::Skill()
    : name(""), manaCost(0), masteryCost(0), Damage(0), effectChance(0.0), effect(nullptr) {}

Skill::Skill(std::string name, int manaCost, int masteryCost, int Damage, double effectChance, Effect *effect)
    : name(name), manaCost(manaCost), masteryCost(masteryCost), Damage(Damage), effectChance(effectChance),
      effect(effect) {}

Skill::~Skill()
{
}

Skill::Skill(const Skill &other)
    : name(other.name), manaCost(other.manaCost), masteryCost(other.masteryCost), Damage(other.Damage), effectChance(other.effectChance),
      effect(other.effect ? other.effect : nullptr) {}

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
            effect = other.effect;
        }
        else
        {
            effect = nullptr;
        }
    }
    return *this;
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
