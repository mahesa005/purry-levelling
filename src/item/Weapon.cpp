#include "../../include/item/Weapon.hpp"

Weapon::Weapon(std::string itemID, std::string itemName, std::string rarity, double baseStat, const std::vector<std::string> &inputEffects)
    : Item(itemID, itemName, "Weapon", rarity, baseStat, false)
{
   damage = static_cast<int>(baseStat);
   initializeEffects(inputEffects);
}

double Weapon::getScaledStat() const
{
   double multiplier = 1.0;
   if (rarity == "S")
      multiplier = 6.0;
   else if (rarity == "A")
      multiplier = 3.0;
   else if (rarity == "B")
      multiplier = 2.0;
   else if (rarity == "C")
      multiplier = 1.5;
   else if (rarity == "D")
      multiplier = 1.2;
   else if (rarity == "E")
      multiplier = 1.0;
   return baseStat * multiplier;
}

void Weapon::useItem(Unit &unit)
{
   unit.setAtkDmg(unit.getAtkDmg() + static_cast<int>(getScaledStat()));
   for (const auto &effect : effects)
   {
      effect->apply(unit, unit);
   }
}

void Weapon::unuseItem(Unit &unit)
{
   unit.setDefense(unit.getDefense() - static_cast<int>(getScaledStat()));
   for (const auto &effect : effects)
   {
      effect->remove(unit, unit);
   }
}

void Weapon::display() const
{
   std::cout << "Weapon: " << itemName << " (Damage: " << getScaledStat() << ")" << std::endl;
}
