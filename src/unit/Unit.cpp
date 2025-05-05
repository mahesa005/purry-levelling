#include "../../include/unit/Unit.hpp"
#include "../../include/skill/Skill.hpp"
#include "../../include/effect/Effect.hpp"

#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"
#define BOLD "\033[1m"
#define UNDERLINE "\033[4m"

Unit::Unit( // user defined constructor
    std::string& name,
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
    int intelligence
    ) : 
    name(name),
    health(health),
    level(level),
    maxHealth(max_health),
    healthRgn(health_rgn),
    currMana(curr_mana),
    maxMana(max_mana),
    manaRgn(mana_rgn),
    atkDamage(atk_damage),
    strength(strength),
    agility(agility),
    intelligence(intelligence),
    isStunned(false), 
    defense(0)
    {
    }

    Unit::Unit(const Unit &other)
        : name(other.name),
          health(other.health),
          level(other.level),
          maxHealth(other.maxHealth),
          healthRgn(other.healthRgn),
          currMana(other.currMana),
          maxMana(other.maxMana),
          manaRgn(other.manaRgn),
          atkDamage(other.atkDamage),
          skills(other.skills), // skills aman karena Skill sudah deep copy
          strength(other.strength),
          agility(other.agility),
          intelligence(other.intelligence),
          isStunned(other.isStunned),
          defense(other.defense)
    {
        // Deep copy activeEffects
        for (auto effectPtr : other.activeEffects)
        {
            if (effectPtr != nullptr)
            {
                activeEffects.push_back(effectPtr->clone());
            }
        }
    }

Unit::~Unit() {
}


    // set & getter functions for unit's attributes
void Unit::setName(const std::string& name) {
    this->name = name;
}

const std::string& Unit::getName() const {
    return name;
}

int Unit::getHealth() const {
    return health;
}
    
void Unit::setHealth(int health) {
    this->health = health;
}

int Unit::getMaxHealth() const{
    return maxHealth;
}

void Unit::setMaxHealth(int maxHealth) {
    this->maxHealth = maxHealth;
}

int Unit::getHealthRgn() const {
    return healthRgn;
}

void Unit::setHealthRgn(int healthRgn) {
    this->healthRgn = healthRgn;
}

int Unit::getCurrMana() const {
    return currMana;
}

void Unit::setCurrMana(int mana) {
    this->currMana = mana;
}

int Unit::getMaxMana() const {
    return maxMana;
}

void Unit::setMaxMana(int maxMana) {
    this->maxMana = maxMana;
}

int Unit::getManaRgn() const {
    return manaRgn;
}

void Unit::setManaRgn(int manaRgn) {
    this->manaRgn = manaRgn;
}

int Unit::getAtkDmg() const {
    return atkDamage;
}

void Unit::setAtkDmg(int atkDamage) {
    this->atkDamage = atkDamage;
}

const std::vector<Skill>& Unit::getSkills() const {
    return skills;
}

const Skill& Unit::getSkill(Skill& skill) const {
    if (skills.empty()) {
        throw std::out_of_range("no skills");
    }
    bool found = false;
    for (int i = 0; i < skills.size() && !found; i++) {
        if (skills[i] == skill) {
            found = true;
            return skills[i];
        }
    }
    throw std::out_of_range("Skill not found");
}

void Unit::addSkill(Skill& skill) {
    skills.push_back(skill);    
}

void Unit::removeSkill(Skill& skill) {
    bool found = false;
    for (int i = 0; i < skills.size() && !found; i++) {
        if (skills[i] == skill) {
            found = true;
            skills.erase(skills.begin() + i);
        }
    }
}

const std::vector<Effect*> Unit::getActiveEffects() const {
    return activeEffects;
}

const Effect* Unit::getEffect(Effect* effect) {
    if (activeEffects.empty()) {
        throw std::out_of_range("no effect");
    }
    bool found = false;
    for (int i = 0; i < activeEffects.size() && !found; i++) {
        if (activeEffects[i] == effect) {
            found = true;
            return activeEffects[i];
        }
    }
    throw std::out_of_range("Effect not found");
}

void Unit::addActiveEffect(Effect *effect)
{
    if (effect != nullptr)
    {
        activeEffects.push_back(effect);
    }
    else
    {
        std::cout << "Attempt to add a null effect!" << std::endl;
    }
}

void Unit::removeActiveEffect(Effect *effect)
{
    bool found = false;
    for (int i = 0; i < activeEffects.size() && !found; i++)
    {
        if (activeEffects[i] == effect)
        {
            found = true;
            activeEffects.erase(activeEffects.begin() + i);
        }
    }
}

void Unit::attack(Unit& target) {
    int damage = calculateBaseDamage();
    std::cout << BOLD << CYAN << "⚔️  " << name << " strikes at " << target.getName() << " dealing " << damage << " damage!" << RESET << std::endl;
    target.takeDamage(damage);
}

// functions for level attribute
void Unit::setLevel(int level)
{
    this->level = level;
}

int Unit::getLevel()
{
    return level;
}

void Unit::addLevel(int addedLevel)
{
    level += addedLevel;
}

void Unit::takeDamage(int damage) {
    // calculate final damage, make sure it's > 0
    int finalDamage = std::max(damage - defense, 0);  
    
    // Decrement HP with finalDamage
    health = std::max(health - finalDamage, 0); //make sure health isn't negative
    
    // armor degradation
    defense = std::max(defense - damage / 10, 0); 
}

void Unit::heal()
{
    if (currMana > maxMana * 0.2)
    {
        currMana -= maxMana * 0.2;
    }
    else
    {
        currMana = 0;
    }
    health = std::min(health + healthRgn, maxHealth);
}

void Unit::restoreMana()
{
    currMana = std::min(currMana + manaRgn, maxMana);
}

void Unit::setStrength(int strengthVal)
{
    strength = strengthVal;
}
void Unit::setAgility(int agilityVal)
{
    agility = agilityVal;
}
void Unit::setIntelligence(int intelligenceVal)
{
    intelligence = intelligenceVal;
}

int Unit::getStrength() const
{
    return strength;
}

int Unit::getAgility() const
{
    return agility;
}
int Unit::getIntelligence() const
{
    return intelligence;
}

void Unit::setStunned(bool stunned)
{
    isStunned = stunned;
}
bool Unit::getStunned() const
{
    return isStunned;
}
void Unit::setDefense(int defense)
{
    this->defense = defense;
}
int Unit::getDefense() const
{
    return defense;
}
void Unit::displayInfo() const
{
    std::cout << CYAN << "===== 🧙 Unit Status Overview =====" << RESET << std::endl;
    std::cout << BOLD << "Name        : " << RESET << name << std::endl;
    std::cout << BOLD << "Health      : " << RESET << health << " / " << maxHealth << std::endl;
    std::cout << BOLD << "Level       : " << RESET << level << std::endl;
    std::cout << BOLD << "HP Regen    : " << RESET << healthRgn << std::endl;
    std::cout << BOLD << "Mana        : " << RESET << currMana << " / " << maxMana << std::endl;
    std::cout << BOLD << "MP Regen    : " << RESET << manaRgn << std::endl;
    std::cout << BOLD << "Attack Dmg  : " << RESET << atkDamage << std::endl;
    std::cout << BOLD << "Strength    : " << RESET << strength << std::endl;
    std::cout << BOLD << "Agility     : " << RESET << agility << std::endl;
    std::cout << BOLD << "Intelligence: " << RESET << intelligence << std::endl;
    std::cout << BOLD << "Stunned     : " << RESET << (isStunned ? RED "Yes ⚡" RESET : GREEN "No" RESET) << std::endl;
    std::cout << BOLD << "Defense     : " << RESET << defense << std::endl;

    std::cout << BOLD << "\nSkills Known:" << RESET << std::endl;
    for (const auto &skill : skills)
    {
        std::cout << "  🔹 " << skill.getName() << std::endl;
    }

    std::cout << BOLD << "\nActive Effects:" << RESET << std::endl;
    for (const auto &effect : activeEffects)
    {
        std::cout << "  ✴️  " << effect->getName() << std::endl;
    }
}

int Unit::calculateBaseDamage() {
    double damage = atkDamage * (1 + strength / 100.0) * (1 + agility / 100.0) * (1 + intelligence / 100.0);
    std::cout << "Base damage calculated: " << damage << std::endl;
    return static_cast<int>(damage); 
}