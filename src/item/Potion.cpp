#include "../../include/item/Potion.hpp"

Potion::Potion(std::string itemID, std::string itemName, std::string rarity, double baseStat, const std::vector<std::string> &inputEffects)
    : Item(itemID, itemName, "Potion", rarity, baseStat, true)
{
   initializeEffects(inputEffects);
}

double Potion::getScaledStat() const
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

void Potion::display() const
{
   std::cout << "Potion: " << itemName << " (Heals/Mana/Effects)" << std::endl;
}

void Potion::useItem(Unit &unit)
{
   for (const auto &effect : effects)
   {
      effect->apply(unit, unit);
   }
}

