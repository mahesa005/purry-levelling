#include "../../include/item/Weapon.hpp"

Weapon::Weapon(std::string itemID, std::string itemName, std::string rarity, double baseStat, std::vector<Effect *> effects)
    : Item(itemID, itemName, "Weapon", rarity, baseStat, false, effects)
{
   damage = static_cast<int>(baseStat);
}

Weapon::~Weapon()
{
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
   for (auto effect : getEffects())
   {
      if (effect)
         effect->apply(unit, unit);
   }
}

void Weapon::useItem(Unit &unit, Unit &target)
{
   unit.setAtkDmg(unit.getAtkDmg() + static_cast<int>(getScaledStat()));
   for (auto effect : getEffects())
   {
      effect->apply(target, unit);
   }
}

void Weapon::unuseItem(Unit &unit)
{
   unit.setAtkDmg(unit.getAtkDmg() - static_cast<int>(getScaledStat()));
   for (auto effect : getEffects())
   {
      if (effect)
         effect->remove(unit, unit);
   }
}

void Weapon::unuseItem(Unit &unit, Unit &target)
{
   unit.setAtkDmg(unit.getAtkDmg() - static_cast<int>(getScaledStat()));
   for (auto effect : getEffects())
   {
      if (effect)
         effect->remove(target, unit);
   }
}

void Weapon::displayItem() const
{
   std::cout << "Weapon: " << itemName << " (Damage: " << getScaledStat() << ")" << std::endl;
}

// std::unique_ptr<Item> Weapon::clone() const
// {
//    return std::make_unique<Weapon>(*this);
// }