#include "../../include/effect/Effect.hpp"
#include "../../include/unit/character/Berserker.hpp"

#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define BOLD "\033[1m"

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

int Effect::getRemainingDuration() const
{
    return remainingDuration;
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

void Effect::apply(Unit &target, Unit &source)
{
    cout << "[Default Effect Called] " << name << " applied to " << target.getName() << endl;
}

void Effect::apply(Unit &target)
{
    cout << "[Default Effect Called] " << name << " applied to " << target.getName() << endl;
}

void Effect::displayEffect()
{
    cout << BOLD << CYAN << "📛 Effect Name: " << RESET << name << endl;
    cout << CYAN << "📝 Description: " << RESET << description << endl;
    cout << CYAN << "⏳ Duration: " << RESET << duration << endl;
    cout << CYAN << "🕐 Remaining Duration: " << RESET << remainingDuration << endl;
}

bool Effect::getOneParam() { return oneParam; }
void Effect::setOneParam(bool oneparam) {oneParam = oneparam; }



/*EFFECT FOR PLAYER*/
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
    cout << GREEN << "💚 [Heal] " << name << " applied: +" << healAmount << " HP to " << source.getName() << RESET << endl;
}

void healByStrength::remove(Unit &target)
{
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

magicDamagebyIntelligence::magicDamagebyIntelligence() : Effect("Magic Damage by Intelligence", "Add Magic damage based on intelligence", 1) {}
magicDamagebyIntelligence::~magicDamagebyIntelligence() {}
void magicDamagebyIntelligence::apply(Unit &target, Unit &source)
{
    int magicDamage = target.getIntelligence();
    target.setAtkDmg(target.getAtkDmg() + magicDamage);
    target.setCurrMana(target.getCurrMana() - magicDamage);
    cout << MAGENTA << "✨ [Magic] " << name << " applied: +" << magicDamage << " Magic Damage to " << target.getName() << RESET << endl;
}
void magicDamagebyIntelligence::remove(Unit &target)
{
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

lifeStealbyIntelligence::lifeStealbyIntelligence() : Effect("Life Steal by Intelligence", "life steal on enemy based on intelligence", 1) {}
lifeStealbyIntelligence::~lifeStealbyIntelligence() {}
void lifeStealbyIntelligence::apply(Unit &target, Unit &source)
{
    int lifeSteal = source.getIntelligence();
    source.setHealth(target.getHealth() + lifeSteal);
    target.setHealth(target.getHealth() - lifeSteal);
    cout << GREEN << "💉 [Life Steal] " << name << " applied: +" << lifeSteal << " HP to " << source.getName() << RESET << endl;
    cout << RED << "💔 [Life Steal] " << name << " applied: -" << lifeSteal << " HP to " << target.getName() << RESET << endl;
}
void lifeStealbyIntelligence::remove(Unit &target)
{
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

increaseMultiplier::increaseMultiplier() : Effect("Increase Multiplier", "Increase damage multiplier", 1) {}
increaseMultiplier::~increaseMultiplier() {}
void increaseMultiplier::apply(Unit &target, Unit &source)
{
    if (Berserker *berserkerTarget = dynamic_cast<Berserker *>(&source))
    {
        berserkerTarget->setCurrentRageMultiplier(berserkerTarget->getCurrentRageMultiplier() + 0.5);
        cout << CYAN << "🔥 [Buff] " << name << " applied: Rage Multiplier now " << berserkerTarget->getCurrentRageMultiplier() << " to " << source.getName() << RESET << endl;
    }
    else
    {
        cout << RED << "⚠️  [Failed] " << name << " could not be applied: Target is not a Berserker." << RESET << endl;
    }
}
void increaseMultiplier::remove(Unit &target)
{
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}


/*EFFECT FOR MOB*/
acidicCorosion::acidicCorosion() : Effect("Acidic Corrosion", "Slime sprays concentrated acid at the target", 3) {}
acidicCorosion::~acidicCorosion() {}
void acidicCorosion::apply(Unit &target, Unit &source)
{
    if (remainingDuration == duration)
    {
        target.addActiveEffect(this);
    }

    target.setHealth(target.getHealth() - source.getAtkDmg());
    cout << RED << "🧪 [Corrode] " << name << " applied: -" << source.getAtkDmg() << " HP to " << target.getName() << RESET << endl;
    remainingDuration -= 1;
}
void acidicCorosion::remove(Unit &target)
{
    target.removeActiveEffect(this);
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
    cout << RED << "🗡️  [Sneak] " << name << " applied: -" << source.getAtkDmg() * 2 << " HP to " << target.getName() << RESET << endl;
    remainingDuration -= 1;
}

void sneakyStab::remove(Unit &target)
{
    target.removeActiveEffect(this);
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
        cout << RED << "🦴 [Shard] " << name << " applied: -50 HP to " << target.getName() << RESET << endl;
    }
    remainingDuration -= 1;
}
void boneShard::remove(Unit &target)
{
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

brutalStrike::brutalStrike() : Effect("Brutal Strike Stun", " damage fisik yang signifikan (1.5x attack biasa) dalam satu pukulan kuat dan berpeluang 0.5 untuk memberikan stun selama 1 turn", 1) {}
brutalStrike::~brutalStrike() {}
void brutalStrike::apply(Unit &target, Unit &source)
{
    target.setStunned(true);
    cout << RED << "💥 [Stun] " << name << " applied: " << target.getName() << " is stunned!" << RESET << endl;
}
void brutalStrike::remove(Unit &target)
{
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

pulverize::pulverize() : Effect("Pulverize", "memberikan damage fisik yang sangat besar (2.5x attack biasa) dan memiliki peluang tinggi untuk menyebabkan efek stun selama 1 turn", 1) {}
pulverize::~pulverize() {}
void pulverize::apply(Unit &target, Unit &source)
{
    target.setStunned(true);
    cout << RED << "💣 [Pulverize] " << name << " applied: Massive damage and stun to " << target.getName() << RESET << endl;
}
void pulverize::remove(Unit &target)
{
    target.removeActiveEffect(this);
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
    cout << RED << "🩸 [Siphon] " << name << " applied: -100 HP to " << target.getName() << RESET << endl;
    cout << GREEN << "❤️‍🩹 [Siphon] " << name << " applied: +30 HP to " << source.getName() << RESET << endl;
    duration -= 1;
}

void soulSiphon::remove(Unit &target)
{
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

infernalCurse::infernalCurse() : Effect("Infernal Curse", "Infernal curse attack", 5) {}
infernalCurse::~infernalCurse() {}
void infernalCurse::apply(Unit &target, Unit &source)
{
    if (remainingDuration == this->duration)
    {
        target.setAtkDmg(std::max(0, target.getAtkDmg() - 200));
        cout << RED << "🔥 [Curse] " << name << " applied: -200 ATK to " << target.getName() << RESET << endl;
        remainingDuration -= 1;
        target.addActiveEffect(this);
    }
    else
    {
        int dot = 0.10 * source.getAtkDmg();
        target.takeDamage(dot);
        cout << RED << "🔥 [Infernal Curse] " << name << " applied: -" << dot << " HP to " << target.getName() << RESET << endl;
    }
}

void infernalCurse::remove(Unit &target)
{
    target.removeActiveEffect(this);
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
    cout << MAGENTA << "🌀 [Decay] " << name << " applied: -20 Mana to " << target.getName() << RESET << endl;
    cout << RED << "🩸 [Decay] " << name << " applied: -150 HP to " << target.getName() << RESET << endl;
    remainingDuration -= 1;
}

void witheringTouch::remove(Unit &target)
{
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}


/*EFFECT FOR ITEM*/

/*Potion*/
detoxification::detoxification() : Effect("Detoxification", "menghilangkan semua effect", 1) {
    setOneParam(true);
}

detoxification::~detoxification() {
}

void detoxification::apply(Unit &target) {
    for (Effect *effect : target.getActiveEffects()) {
        effect->remove(target);
    }
    cout << BOLD << YELLOW << "[✨ Detoxification Activated ✨] " << RESET
         << CYAN << name << RESET
         << " has " << GREEN << "cleansed all lingering effects" << RESET <<endl;
}

void detoxification::remove(Unit &target) {
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}


/*Armor*/
dragonsFear::dragonsFear() : Effect("Dragon's Fear", "mengurangi 50% damage selama 3 turn", 3) {
    setOneParam(true);
}
dragonsFear::~dragonsFear() {
}

void dragonsFear::apply(Unit &target) {
    if (remainingDuration == this->duration) {
        cout << "added" << endl;
        target.addActiveEffect(this);
    }
    target.setAtkDmg(target.getAtkDmg() * 0.5);
    cout << RED << "🐉 [Dragon's Fear] " << name << " applied: -50% Attack Damage to " << target.getName() << RESET << endl;
    remainingDuration -= 1;
}


void dragonsFear::remove(Unit &target) {
    target.removeActiveEffect(this);
    target.setAtkDmg(target.getAtkDmg() * 2); // Restore original damage
    cout << GREEN << "🐉 [Dragon's Fear] " << name << " removed: Attack Damage restored to original value for " << target.getName() << RESET << endl;
}

manaShield::manaShield() : Effect("Mana Shield", "meningkatkan defense 50% selama 3 turn, mengurangi mana 20% setiap turn", 3) {
    setOneParam(true);
}

manaShield::~manaShield() {
}

void manaShield::apply(Unit &target) {
    if (remainingDuration == duration) {
        target.addActiveEffect(this);
        cout << BLUE << "🛡️ [Mana Shield] " << name << " applied: +50% Defense to " << target.getName() << RESET << endl;
        target.setDefense(target.getDefense() * 1.5); // Increase defense by 50%
    }
   
    target.setCurrMana(target.getCurrMana() * 0.8); // Decrease mana by 20%
    cout << BLUE << "💧 [Mana Shield] " << name << " applied: -20% Mana to " << target.getName() << RESET << endl;
    remainingDuration -= 1;
}

void manaShield::remove(Unit &target) {
    target.removeActiveEffect(this);
    target.setDefense(target.getDefense() / 1.5); // Restore original defense
    cout << GREEN << "🛡️ [Mana Shield] " << name << " removed: Defense restored to original value for " << target.getName() << RESET << endl;
}


/*Weapon*/
frostBurn::frostBurn() : Effect("Frost Burn", "memicu salah satu efek acak: Burn atau Freeze", 1)
{
    setOneParam(true);
}

frostBurn::~frostBurn() {
}

void frostBurn::apply(Unit &target) {
    int randomEffect = rand() % 2;
    if (randomEffect == 0) {
        cout << BLUE << "❄️ [Frost] " << name << " applied: Freeze effect on " << target.getName() << RESET << endl;
        target.setStunned(true); // Apply freeze effect
    } else {
        target.setHealth(target.getHealth() - 100); // Apply burn effect
        cout << RED << "🔥 [Burn] " << name << " applied: -100 HP to " << target.getName() << RESET << endl;
    }
}

void frostBurn::remove(Unit &target) {
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

/* Armor/Pendant */
eternalLife::eternalLife() : Effect("Eternal Life", "memberikan 5% HP & MP selama 5 turn", 5) {
    setOneParam(true);
}

eternalLife::~eternalLife() {
}

void eternalLife::apply(Unit &target) {

    if (remainingDuration == this->duration) {
        target.addActiveEffect(this);
    }
    target.setHealth(std::min(static_cast<int>(target.getHealth() * 1.05), target.getMaxHealth())); // Increase health regeneration by 5
    target.setCurrMana(std::min(static_cast<int>(target.getCurrMana() * 1.05), target.getMaxMana())); // Increase mana regeneration by 5
    cout << GREEN << "🌱 [Eternal Life] " << name << " applied: +5% HP & MP to " << target.getName() << RESET << endl;
    remainingDuration -= 1;
}

void eternalLife::remove(Unit &target) {
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}

/*POTION*/
tearsOfTheMoon::tearsOfTheMoon() : Effect("Tears of the Moon", "memberikan 30% HP", 1) {
    setOneParam(true);
}
tearsOfTheMoon::~tearsOfTheMoon() {
}

void tearsOfTheMoon::apply(Unit &target) {
    target.setHealth(std::min(static_cast<int>(target.getHealth() * 1.30), target.getMaxHealth())); // Increase health regeneration by 30
    cout << BLUE << "🌙 [Tears of the Moon] " << name << " applied: +30% HP to " << target.getName() << RESET << endl;
}

void tearsOfTheMoon::remove(Unit &target) {
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}


/*Pendant*/
sebastiansLuckyTooth::sebastiansLuckyTooth() : Effect("Sebastian's Lucky Tooth", "memberikan 1 kesempatan untuk revive", 1) {
    setOneParam(true);
}
sebastiansLuckyTooth::~sebastiansLuckyTooth() {
}

void sebastiansLuckyTooth::apply(Unit &target) {
    if (remainingDuration == this->duration) {
        target.addActiveEffect(this);
        remainingDuration -= 1;
    }
    if (target.getHealth() < 0) {
        target.setHealth(target.getMaxHealth());
        cout << GREEN << "🍀 [Sebastian's Lucky Tooth] " << name << " applied: Revived " << target.getName() << RESET << endl;
    }
}

void sebastiansLuckyTooth::remove(Unit &target) {
    target.removeActiveEffect(this);
    cout << "[Effect] " << name << " removed from " << target.getName() << endl;
}



/*CLONE FUNC*/
Effect *detoxification::clone() const
{
    return new detoxification(*this);
}
Effect *dragonsFear::clone() const
{
    return new dragonsFear(*this);
}
Effect *manaShield::clone() const
{
    return new manaShield(*this);
}
Effect *frostBurn::clone() const
{
    return new frostBurn(*this);
}
Effect *eternalLife::clone() const
{
    return new eternalLife(*this);
}
Effect *tearsOfTheMoon::clone() const
{
    return new tearsOfTheMoon(*this);
}
Effect *sebastiansLuckyTooth::clone() const
{
    return new sebastiansLuckyTooth(*this);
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
