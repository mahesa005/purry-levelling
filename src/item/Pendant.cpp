#include "../../include/item/Pendant.hpp"

Pendant::Pendant(std::string itemID, std::string itemName, std::string rarity, double baseStat, std::vector<Effect *> effects)
    : Item(itemID, itemName, "Pendant", rarity, baseStat, false, effects)
{
}
Pendant::~Pendant()
{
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

void Pendant::displayItem() const
{
   std::cout << "Pendant: " << itemName << " (Passive Effects)" << std::endl;
}

void Pendant::useItem(Unit &unit)
{
   for (auto effect : getEffects())
   {
      if (effect)
         effect->apply(unit, unit);
   }
}

void Pendant::unuseItem(Unit &unit)
{
   for (auto effect : getEffects())
   {
      if (effect)
         effect->remove(unit, unit);
   }
}

// std::unique_ptr<Item> Pendant::clone() const
// {
//    return std::make_unique<Pendant>(*this);
// }
