// // WEAPON <ITEM ID>
// // ARMOR_HEAD <ITEM ID>
// // ARMOR_BODY <ITEM ID>
// // ARMOR_FOOT <ITEM ID>
// // PENDANT <ITEM ID>

#include "../../include/inventory/Equipment.hpp"
#include "../../include/item/Armor.hpp"
#include "../../include/item/Pendant.hpp"
#include "../../include/item/Weapon.hpp"
#include <iostream>
#include <stdexcept>


Armor::Armor(std::string itemID, std::string itemName, std::string rarity, double baseStat, std::vector<Effect *> effects)
    : Item(itemID, itemName, "Armor", rarity, baseStat, false, effects) {
    defense = static_cast<int>(baseStat);
}

Armor::~Armor() {}

void Armor::displayItem() const {
    std::cout << "Armor: " << itemName << " (Defense: " << getScaledStat() << ")" << std::endl;
}

void Armor::useItem(Unit &unit) {
    unit.setDefense(unit.getDefense() + static_cast<int>(getScaledStat()));
    for (auto effect : getEffects()) {
        if (effect) effect->apply(unit, unit);
    }
}

void Armor::unuseItem(Unit &unit) {
    unit.setDefense(unit.getDefense() - static_cast<int>(getScaledStat()));
    for (auto effect : getEffects()) {
        if (effect) effect->remove(unit);
    }
}

std::string Armor::getArmorType() const {
    return armorType;
}

double Armor::getScaledStat() const {
    double multiplier = 1.0;
    if (rarity == "S") multiplier = 6.0;
    else if (rarity == "A") multiplier = 3.0;
    else if (rarity == "B") multiplier = 2.0;
    else if (rarity == "C") multiplier = 1.5;
    else if (rarity == "D") multiplier = 1.2;
    else if (rarity == "E") multiplier = 1.0;
    return baseStat * multiplier;
}

std::unique_ptr<Item> Armor::clone() const {
    return std::make_unique<Armor>(*this);
}
