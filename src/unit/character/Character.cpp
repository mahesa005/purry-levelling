// #include "../../../include/unit/character/Character.hpp"
// #include "../../../include/skill/Skill.hpp"
// #include "../../../include/effect/Effect.hpp"

// Character::Character(
//         std::string name,
//         int health,
//         int level,
//         int max_health,
//         int health_rgn,
//         int curr_mana,
//         int max_mana,
//         int mana_rgn,
//         int atk_damage,
//         int strength,
//         int agility,
//         int intelligence,
//         int exp,
//         int mastery,
//         int gold
// ) : Unit(
//         name,
//         health,
//         level,
//         max_health,
//         health_rgn,
//         curr_mana,
//         max_mana,
//         mana_rgn,
//         atk_damage,
//         strength,
//         agility,
//         intelligence
// ),
// exp(0), mastery(mastery), gold(gold), expCapacity(100)
// {}

// Character::~Character() {};

// int Character::getCharacterExp() const {
//     return exp;
// }
// int Character::getExpCapacity() const {
//     return expCapacity;
// }
// int Character::getCharacterMastery() const {
//     return mastery;
// }
// int Character::getCharacterGold() const {
//     return gold;
// }

// void Character::setCharacterExp(int expAmount) {
//     exp = expAmount;
// }
// void Character::setExpCapacity(int expCapacity) {
//     this->expCapacity = expCapacity; // increase exp cap for every level up
// }
// void Character::setCharacterMastery(int masteryAmount) {
//     mastery = masteryAmount;
// }
// void Character::setCharacterGold(int goldAmount) {
//     gold = goldAmount;
// }
// void Character::addCharacterExp(int expAmount) {
//     exp += expAmount;
//     while (exp >= expCapacity) {
//         exp -= expCapacity;
//         levelUp();
//     }
// }
// void Character::addCharacterMastery(int masteryAmount) {
//     mastery += masteryAmount;
// }
// void Character::addCharacterGold(int goldAmount) {
//     gold += goldAmount;
// }

// void Character::removeCharacterMastery(int masteryAmount) {
//     mastery -= masteryAmount;
//     if (mastery < 0) {
//         mastery = 0;
//     }
// }
// void Character::removeCharacterGold(int goldAmount) {
//     gold -= goldAmount;
//     if (gold < 0) {
//         gold = 0;
//     }
// }

// void Character::increaseExpCapacity() {
//     expCapacity = static_cast<int>(expCapacity * (1.05 + (level / 1000.0))); // slow exponential increase for exp cap
// }

// void Character::useSkill(const Skill* skill, Unit& target) {
//     std::cout << "Using skill: " << skill->getName() << " on " << target.getName() << std::endl;

//     if (currMana < skill->getManaCost())
//     {
//         std::cout << "Not enough mana to use " << skill->getName() << std::endl;
//         return;
//     }

//     currMana -= skill->getManaCost();
//     std::cout << name << " uses " << skill->getName() << " on " << target.getName() << std::endl;

//     if (skill->getEffect() != nullptr)
//     {
//         Effect *clonedEffect = skill->getEffect()->clone();

//         target.addActiveEffect(clonedEffect);
//         clonedEffect->apply(target, *this);
//         target.takeDamage(skill->getDamage());
//     }
// }

// void Character::attack(Unit& target) {
//     std::cout << name << " attacks " << target.getName() << std::endl;
//     Unit::attack(target); // Call the base class attack method
// }

// void Character::reset() {
//     health = maxHealth;
//     currMana = maxMana;
// }

// void Character::displayInfo() const {
//     Unit::displayInfo(); // Call the base class displayInfo
//     std::cout << "Experience: " << exp << " / " << expCapacity << std::endl;
//     std::cout << "Mastery: " << mastery << std::endl;
//     std::cout << "Gold: " << gold << std::endl;
// }