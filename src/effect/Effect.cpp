<<<<<<< HEAD
#include "../../include/effect/Effect.hpp"
#include "../../include/unit/character/Berserker.hpp"

Effect::Effect() : name(""), description(""), duration(0), remainingDuration(0) {}
Effect::Effect(string name, string description, int duration) : name(name), description(description), duration(duration), remainingDuration(duration) {}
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

string Effect::getDescription() const
{
    return description;
}

void Effect::setDescription(string description)
{
    this->description = description;
}

void Effect::setRemainingDuration(int remainingDuration)
{
    this->remainingDuration = remainingDuration;
}

void Effect::setName(string name)
{
    this->name = name;
}

string Effect::getName() const
{
    return name;
}

int Effect::getDuration() const
{
    return duration;
}

void Effect::setDuration(int duration)
{
    this->duration = duration;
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

healByStrength::healByStrength() : Effect("Heal by Strength", "Heal based on strength", 1) {}
healByStrength::~healByStrength() {}

void healByStrength::apply(Unit &target, Unit &source)
{
    int healAmount = target.getStrength();
    int newHealth = target.getHealth() + healAmount;
    if (newHealth > target.getMaxHealth())
    {
        newHealth = target.getMaxHealth();
    }
    target.setHealth(newHealth);
    cout << "[Effect] " << name << " applied: +" << healAmount << " HP to " << target.getName() << endl;
}

void healByStrength::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

magicDamagebyIntelligence::magicDamagebyIntelligence() : Effect("Magic Damage by Intelligence", "Add Magic damage based on intelligence", 1) {}
magicDamagebyIntelligence::~magicDamagebyIntelligence() {}
void magicDamagebyIntelligence::apply(Unit &target, Unit &source)
{
    int magicDamage = target.getIntelligence();
    target.setAtkDmg(target.getAtkDmg() + magicDamage);
    target.setCurrMana(target.getCurrMana() - magicDamage);
    cout << "[Effect] " << name << " applied: +" << magicDamage << " Magic Damage to " << target.getName() << endl;
}
void magicDamagebyIntelligence::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

lifeStealbyIntelligence::lifeStealbyIntelligence() : Effect("Life Steal by Intelligence", "life steal on enemy based on intelligence", 1) {}
lifeStealbyIntelligence::~lifeStealbyIntelligence() {}
void lifeStealbyIntelligence::apply(Unit &target, Unit &source)
{
    int lifeSteal = source.getIntelligence();
    source.setHealth(target.getHealth() + lifeSteal);
    target.setHealth(target.getHealth() - lifeSteal);
    cout << "[Effect] " << name << " applied: +" << lifeSteal << " HP to " << source.getName() << endl;
    cout << "[Effect] " << name << " applied: -" << lifeSteal << " HP to " << target.getName() << endl;
}
void lifeStealbyIntelligence::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

increaseMultiplier::increaseMultiplier() : Effect("Increase Multiplier", "Increase damage multiplier", 1) {}
increaseMultiplier::~increaseMultiplier() {}
void increaseMultiplier::apply(Unit &target, Unit &source)
{
    if (Berserker *berserkerTarget = dynamic_cast<Berserker *>(&target))
    {
        berserkerTarget->setRageMultiplier(berserkerTarget->getRageMultiplier() + 0.5);
        cout << "[Effect] " << name << " applied: +" << berserkerTarget->getRageMultiplier() << " Rage Multiplier to " << target.getName() << endl;
    }
    else
    {
        cout << "[Effect] " << name << " could not be applied: Target is not a Berserker." << endl;
    }
}
void increaseMultiplier::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

acidicCorosion::acidicCorosion() : Effect("Acidic Corrosion", "Slime sprays concentrated acid at the target", 3) {}
acidicCorosion::~acidicCorosion() {}
void acidicCorosion::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {
        //target.addActiveEffect(this);
    }
    target.setHealth(target.getHealth() - source.getAtkDmg());
    cout << "[Effect] " << name << " applied: -" << source.getAtkDmg() << " HP to " << target.getName() << endl;
    remainingDuration -= 1;
}
void acidicCorosion::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

sneakyStab::sneakyStab() : Effect("Sneaky Stab", "Goblin disappear for a minute, and then stab the enemy gives 2 times basic damage", 3) {}
sneakyStab::~sneakyStab() {}
void sneakyStab::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {
        //target.addActiveEffect(this);
    }
    target.setHealth(target.getHealth() - (source.getAtkDmg() * 2));
    cout << "[Effect] " << name << " applied: -" << source.getAtkDmg() * 2 << " HP to " << target.getName() << endl;
    remainingDuration -= 1;
}

void sneakyStab::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

boneShard::boneShard() : Effect("Bone Shard", "Bone shard attack", 2)
{
}
boneShard::~boneShard() {}
void boneShard::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {
        //target.addActiveEffect(this);
    }
    else if (remainingDuration == 1)
    {
        target.takeDamage(50);
        cout << "[Effect] " << name << " applied: -5 HP to " << target.getName() << endl;
    }
    remainingDuration -= 1;
}
void boneShard::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

brutalStrike::brutalStrike() : Effect("Brutal Strike Stun", " damage fisik yang signifikan (1.5x attack biasa) dalam satu pukulan kuat dan berpeluang 0.5 untuk memberikan stun selama 1 turn", 1) {}
brutalStrike::~brutalStrike() {}
void brutalStrike::apply(Unit &target, Unit &source)
{
    target.setStunned(true);
    cout << "[Effect] " << name << " applied: Stunned " << target.getName() << endl;
}
void brutalStrike::remove(Unit &target, Unit &source)
{

    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

pulverize::pulverize() : Effect("Pulverize", "memberikan damage fisik yang sangat besar (2.5x attack biasa) dan memiliki peluang tinggi untuk menyebabkan efek stun selama 1 turn", 1) {}
pulverize::~pulverize() {}
void pulverize::apply(Unit &target, Unit &source)
{
    target.setStunned(true);
    cout << "[Effect] " << name << " applied: Stunned " << target.getName() << endl;
}
void pulverize::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

soulSiphon::soulSiphon() : Effect("Soul Siphon", "Vampire attack", 2) {}
soulSiphon::~soulSiphon() {}
void soulSiphon::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {

        //target.addActiveEffect(this);
    }
    target.takeDamage(100);
    source.setHealth(std::min(source.getHealth() + 30, source.getMaxHealth()));
    cout << "[Effect] " << name << " applied: -100 HP to " << target.getName() << endl;
    cout << "[Effect] " << name << " applied: +30 HP to " << source.getName() << endl;
    duration -= 1;
}

void soulSiphon::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

infernalCurse::infernalCurse() : Effect("Infernal Curse", "Infernal curse attack", 5) {}
infernalCurse::~infernalCurse() {}
void infernalCurse::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {
        target.setAtkDmg(std::max(0, target.getAtkDmg() - 200));
        cout << "[Effect] " << name << " applied: -" << 200 << " ATK to " << target.getName() << endl;
        remainingDuration -= 1;
        //target.addActiveEffect(this);
    }
    else
    {
        target.takeDamage(0.10 * source.getAtkDmg());
        cout << "[Effect] " << name << " applied: " << 0.10 * source.getAtkDmg() << "HP to " << target.getName() << endl;
    }
}

void infernalCurse::remove(Unit &target, Unit &source) 
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

witheringTouch::witheringTouch() : Effect("Withering Touch", "memberikan damage sihir gelap secara terus-menerus (menggunakan INT) selama 4 turn dan juga mengurangi mana pemain", 4)
{
}

witheringTouch::~witheringTouch() {}
void witheringTouch::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {
        //target.addActiveEffect(this);
    }
    target.setCurrMana(std::max(0, target.getCurrMana() - 20));
    target.takeDamage(150);
    cout << "[Effect] " << name << " applied: -20 mana to " << target.getName() << endl;
    cout << "[Effect] " << name << " applied: -150 HP to " << target.getName() << endl;
    remainingDuration -= 1;
}

void witheringTouch::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}


Effect *healByStrength::clone() const
{
    return new healByStrength(*this);
}

Effect *magicDamagebyIntelligence::clone() const
{
    return new magicDamagebyIntelligence(*this);
}

Effect *lifeStealbyIntelligence::clone() const
{
    return new lifeStealbyIntelligence(*this);
}

Effect *increaseMultiplier::clone() const
{
    return new increaseMultiplier(*this);
}

Effect *acidicCorosion::clone() const
{
    return new acidicCorosion(*this);
}

Effect *sneakyStab::clone() const
{
    return new sneakyStab(*this);
}

Effect *boneShard::clone() const
{
    return new boneShard(*this);
}

Effect *brutalStrike::clone() const
{
    return new brutalStrike(*this);
}

Effect *pulverize::clone() const
{
    return new pulverize(*this);
}

Effect *soulSiphon::clone() const
{
    return new soulSiphon(*this);
}

Effect *infernalCurse::clone() const
{
    return new infernalCurse(*this);
}

Effect *witheringTouch::clone() const
{
    return new witheringTouch(*this);
}
=======
#include "../../include/effect/Effect.hpp"
#include "../../include/unit/character/Berserker.hpp"

Effect::Effect() : name(""), description(""), duration(0), remainingDuration(0) {}
Effect::Effect(string name, string description, int duration) : name(name), description(description), duration(duration), remainingDuration(duration) {}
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

string Effect::getDescription() const
{
    return description;
}

void Effect::setDescription(string description)
{
    this->description = description;
}

void Effect::setRemainingDuration(int remainingDuration)
{
    this->remainingDuration = remainingDuration;
}

void Effect::setName(string name)
{
    this->name = name;
}

string Effect::getName() const
{
    return name;
}

int Effect::getDuration() const
{
    return duration;
}

void Effect::setDuration(int duration)
{
    this->duration = duration;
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

healByStrength::healByStrength() : Effect("Heal by Strength", "Heal based on strength", 1) {}
healByStrength::~healByStrength() {}

void healByStrength::apply(Unit &target, Unit &source)
{
    int healAmount = source.getStrength();
    int newHealth = source.getHealth() + healAmount;
    if (newHealth > source.getMaxHealth())
    {
        newHealth = source.getMaxHealth();
    }
    source.setHealth(newHealth);
    cout << "[Effect] " << name << " applied: +" << healAmount << " HP to " << source.getName() << endl;
}

void healByStrength::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

magicDamagebyIntelligence::magicDamagebyIntelligence() : Effect("Magic Damage by Intelligence", "Add Magic damage based on intelligence", 1) {}
magicDamagebyIntelligence::~magicDamagebyIntelligence() {}
void magicDamagebyIntelligence::apply(Unit &target, Unit &source)
{
    int magicDamage = target.getIntelligence();
    target.setAtkDmg(target.getAtkDmg() + magicDamage);
    target.setCurrMana(target.getCurrMana() - magicDamage);
    cout << "[Effect] " << name << " applied: +" << magicDamage << " Magic Damage to " << target.getName() << endl;
}
void magicDamagebyIntelligence::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

lifeStealbyIntelligence::lifeStealbyIntelligence() : Effect("Life Steal by Intelligence", "life steal on enemy based on intelligence", 1) {}
lifeStealbyIntelligence::~lifeStealbyIntelligence() {}
void lifeStealbyIntelligence::apply(Unit &target, Unit &source)
{
    int lifeSteal = source.getIntelligence();
    source.setHealth(target.getHealth() + lifeSteal);
    target.setHealth(target.getHealth() - lifeSteal);
    cout << "[Effect] " << name << " applied: +" << lifeSteal << " HP to " << source.getName() << endl;
    cout << "[Effect] " << name << " applied: -" << lifeSteal << " HP to " << target.getName() << endl;
}
void lifeStealbyIntelligence::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

increaseMultiplier::increaseMultiplier() : Effect("Increase Multiplier", "Increase damage multiplier", 1) {}
increaseMultiplier::~increaseMultiplier() {}
void increaseMultiplier::apply(Unit &target, Unit &source)
{
    if (Berserker *berserkerTarget = dynamic_cast<Berserker *>(&target))
    {
        berserkerTarget->setRageMultiplier(berserkerTarget->getRageMultiplier() + 0.5);
        cout << "[Effect] " << name << " applied: +" << berserkerTarget->getRageMultiplier() << " Rage Multiplier to " << target.getName() << endl;
    }
    else
    {
        cout << "[Effect] " << name << " could not be applied: Target is not a Berserker." << endl;
    }
}
void increaseMultiplier::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

acidicCorosion::acidicCorosion() : Effect("Acidic Corrosion", "Slime sprays concentrated acid at the target", 3) {}
acidicCorosion::~acidicCorosion() {}
void acidicCorosion::apply(Unit &target, Unit &source)
{
    if (remainingDuration == 3)
    {
        // Cek apakah objek ini masih valid
        if (this != nullptr)
        {
            target.addActiveEffect(this);
        }
        else
        {
            std::cout << "Effect is not valid!" << std::endl;
            return; // Hindari memasukkan pointer yang tidak valid
        }
    }

    target.setHealth(target.getHealth() - source.getAtkDmg());
    std::cout << "[Effect] " << name << " applied: -" << source.getAtkDmg() << " HP to " << target.getName() << std::endl;
    remainingDuration -= 1;
}
void acidicCorosion::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

sneakyStab::sneakyStab() : Effect("Sneaky Stab", "Goblin disappear for a minute, and then stab the enemy gives 2 times basic damage", 3) {}
sneakyStab::~sneakyStab() {}
void sneakyStab::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {
        target.addActiveEffect(this);
    }
    target.setHealth(target.getHealth() - (source.getAtkDmg() * 2));
    cout << "[Effect] " << name << " applied: -" << source.getAtkDmg() * 2 << " HP to " << target.getName() << endl;
    remainingDuration -= 1;
}

void sneakyStab::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

boneShard::boneShard() : Effect("Bone Shard", "Bone shard attack", 2)
{
}
boneShard::~boneShard() {}
void boneShard::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {
        target.addActiveEffect(this);
    }
    else if (remainingDuration == 1)
    {
        target.takeDamage(50);
        cout << "[Effect] " << name << " applied: -5 HP to " << target.getName() << endl;
    }
    remainingDuration -= 1;
}
void boneShard::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

brutalStrike::brutalStrike() : Effect("Brutal Strike Stun", " damage fisik yang signifikan (1.5x attack biasa) dalam satu pukulan kuat dan berpeluang 0.5 untuk memberikan stun selama 1 turn", 1) {}
brutalStrike::~brutalStrike() {}
void brutalStrike::apply(Unit &target, Unit &source)
{
    target.setStunned(true);
    cout << "[Effect] " << name << " applied: Stunned " << target.getName() << endl;
}
void brutalStrike::remove(Unit &target, Unit &source)
{

    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

pulverize::pulverize() : Effect("Pulverize", "memberikan damage fisik yang sangat besar (2.5x attack biasa) dan memiliki peluang tinggi untuk menyebabkan efek stun selama 1 turn", 1) {}
pulverize::~pulverize() {}
void pulverize::apply(Unit &target, Unit &source)
{
    target.setStunned(true);
    cout << "[Effect] " << name << " applied: Stunned " << target.getName() << endl;
}
void pulverize::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

soulSiphon::soulSiphon() : Effect("Soul Siphon", "Vampire attack", 2) {}
soulSiphon::~soulSiphon() {}
void soulSiphon::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {

        target.addActiveEffect(this);
    }
    target.takeDamage(100);
    source.setHealth(std::min(source.getHealth() + 30, source.getMaxHealth()));
    cout << "[Effect] " << name << " applied: -100 HP to " << target.getName() << endl;
    cout << "[Effect] " << name << " applied: +30 HP to " << source.getName() << endl;
    duration -= 1;
}

void soulSiphon::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

infernalCurse::infernalCurse() : Effect("Infernal Curse", "Infernal curse attack", 5) {}
infernalCurse::~infernalCurse() {}
void infernalCurse::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {
        target.setAtkDmg(std::max(0, target.getAtkDmg() - 200));
        cout << "[Effect] " << name << " applied: -" << 200 << " ATK to " << target.getName() << endl;
        remainingDuration -= 1;
        target.addActiveEffect(this);
    }
    else
    {
        target.takeDamage(0.10 * source.getAtkDmg());
        cout << "[Effect] " << name << " applied: " << 0.10 * source.getAtkDmg() << "HP to " << target.getName() << endl;
    }
}

void infernalCurse::remove(Unit &target, Unit &source) 
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

witheringTouch::witheringTouch() : Effect("Withering Touch", "memberikan damage sihir gelap secara terus-menerus (menggunakan INT) selama 4 turn dan juga mengurangi mana pemain", 4)
{
}

witheringTouch::~witheringTouch() {}
void witheringTouch::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {
        target.addActiveEffect(this);
    }
    target.setCurrMana(std::max(0, target.getCurrMana() - 20));
    target.takeDamage(150);
    cout << "[Effect] " << name << " applied: -20 mana to " << target.getName() << endl;
    cout << "[Effect] " << name << " applied: -150 HP to " << target.getName() << endl;
    remainingDuration -= 1;
}

void witheringTouch::remove(Unit &target, Unit &source)
{
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}


Effect *healByStrength::clone() const
{
    return new healByStrength(*this);
}

Effect *magicDamagebyIntelligence::clone() const
{
    return new magicDamagebyIntelligence(*this);
}

Effect *lifeStealbyIntelligence::clone() const
{
    return new lifeStealbyIntelligence(*this);
}

Effect *increaseMultiplier::clone() const
{
    return new increaseMultiplier(*this);
}

Effect *acidicCorosion::clone() const
{
    return new acidicCorosion(*this);
}

Effect *sneakyStab::clone() const
{
    return new sneakyStab(*this);
}

Effect *boneShard::clone() const
{
    return new boneShard(*this);
}

Effect *brutalStrike::clone() const
{
    return new brutalStrike(*this);
}

Effect *pulverize::clone() const
{
    return new pulverize(*this);
}

Effect *soulSiphon::clone() const
{
    return new soulSiphon(*this);
}

Effect *infernalCurse::clone() const
{
    return new infernalCurse(*this);
}

Effect *witheringTouch::clone() const
{
    return new witheringTouch(*this);
}
>>>>>>> eb11801580a162697ffaca35e9031421c83b0d24
