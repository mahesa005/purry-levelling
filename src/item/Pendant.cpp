#include "../../include/item/Pendant.hpp"

Pendant::Pendant(std::string itemID, std::string itemName, std::string rarity, double baseStat, const std::vector<std::string> &inputEffects)
    : Item(itemID, itemName, "Pendant", rarity, baseStat, false)
{
   initializeEffects(inputEffects);
}

double Pendant::getScaledStat() const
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

void Pendant::display() const
{
   std::cout << "Pendant: " << itemName << " (Passive Effects)" << std::endl;
}

void Pendant::useItem(Unit &unit)
{
   for (const auto &effect : effects)
   {
      effect->apply(unit, unit);
   }
}

void Pendant::unuseItem(Unit &unit)
{
   for (const auto &effect : effects)
   {
      effect->remove(unit, unit);
   }
}