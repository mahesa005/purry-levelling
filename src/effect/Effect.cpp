#include "../../include/effect/Effect.hpp"

Effect::Effect() : name(""), description(""), duration(0), remainingDuration(0) {}
Effect::Effect(string name, string description, int duration) : name(name), description(description), duration(duration), remainingDuration(0) {}
Effect::~Effect() {}
Effect::Effect(const Effect &other) : name(other.name), description(other.description), duration(other.duration), remainingDuration(other.remainingDuration) {}
Effect &Effect::operator=(const Effect &other)
{
    if (this != &other)
    {
        name = other.name;
        description = other.description;
        duration = other.duration;
        remainingDuration = other.remainingDuration;
    }
    return *this;
}

bool Effect::operator==(const Effect &other) const
{
    return (name == other.name && description == other.description && duration == other.duration && remainingDuration == other.remainingDuration);
}

void Effect::displayEffect()
{
    cout << "Effect Name: " << name << endl;
    cout << "Description: " << description << endl;
    cout << "Duration: " << duration << endl;
    cout << "Remaining Duration: " << remainingDuration << endl;
}

healByStrength::healByStrength() : Effect("Heal by Strength", "Heal based on strength", 3) {}
healByStrength::~healByStrength() {}

void healByStrength::apply(Unit &target)
{
    int healAmount = target.getStrength() * 2; // Misalnya healing = 2x strength
    int newHealth = target.getHealth() + healAmount;
    if (newHealth > target.getMaxHealth())
    {
        newHealth = target.getMaxHealth();
    }
    target.setHealth(newHealth);
    cout << "[Effect] " << name << " applied: +" << healAmount << " HP to " << target.getName() << endl;
}

void healByStrength::remove(Unit &target)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}
