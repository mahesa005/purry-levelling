#include "../../include/unit/Unit.hpp"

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
    const std::vector<Skill>& skills,
    const std::vector<Effect>& active_effects,
    int strength,
    int agility,
    int intelligence
    ) : 
    maxHealth(max_health), 
    healthRgn(health_rgn), 
    currMana(curr_mana), 
    maxMana(max_mana), 
    manaRgn(mana_rgn), 
    atkDamage(atk_damage),
    activeEffects(active_effects) 
    {
        this->name = name;
        this->health = health;
        this->level = level;
        this->skills = skills;
        this->strength = strength;
        this->agility = agility;
        this-> intelligence;
    }

Unit::Unit(const Unit& other) //copy constructor
    : 
    name(other.name), 
    health(other.health), 
    level(other.level), 
    maxHealth(other.maxHealth),
    healthRgn(other.healthRgn),
    currMana(other.currMana),
    maxMana(other.maxMana),
    manaRgn(other.manaRgn),
    atkDamage(other.atkDamage),
    skills(other.skills),
    activeEffects(other.activeEffects), 
    strength(other.strength),
    agility(other.agility),
    intelligence(other.intelligence)
    {}

Unit::~Unit() {}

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
    this->currMana = currMana;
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

const Skill& Unit::getSkill(string& skillName) const {
    if (skills.empty()) return &Skill;
    bool found = false;
    for (int i = 0; i < skills.end && found == false; i++) {
        if (skills[i].name == skillName) {
            return skills[i];
        }
    }
    return skills;
}

void addSkill(Skill skill);

void removeSkill(Skill skill);

const std::vector<Effect>& getActiveEffects() const;

const Effect& getEffect(std::string& effectName);

void addActiveEffect(Effect effect);

void removeActiveEffect(Effect effect);

    // functions for level attribute
void setLevel(int level);

int getLevel();

void addLevel();

    // Take damage function
void takeDamage(int damage);

void heal();

void restoreMana();

void setStrength(int strengthVal);
void setAgility(int AgilityVal);
void setIntelligence(int intelligenceVal);

int getStrength();
int getAgility();
int getIntelligence();
