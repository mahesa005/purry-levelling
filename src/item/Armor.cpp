#include "../../include/item/Armor.hpp"
#include "../../include/effect/Effect.hpp"
#include "../../include/item/Item.hpp"

std::string_view toString(ArmorType armorType) noexcept
{
   switch (armorType)
   {
   case ArmorType::Head:
      return "Head";
   case ArmorType::Body:
      return "Body";
   case ArmorType::Leg:
      return "Leg";
   }
}

Armor::Armor(std::string itemID, std::string itemName, std::string rarity, double baseStat, std::vector<Effect *> effects)
    : Item(itemID, itemName, "Armor", rarity, baseStat, false, effects)
{
   defense = static_cast<int>(baseStat);
}

Armor::~Armor()
{
}

string Armor::getArmorType() const
{
   if (armorType == "Head")
   {
      return "Head";
   }
   else if (armorType == "Body")
   {
      return "Body";
   }
   else if (armorType == "Leg")
   {
      return "Leg";
   }
}

double Armor::getScaledStat() const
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

void Armor::displayItem() const
{
   std::cout << "Armor: " << itemName << " (Defense: " << getScaledStat() << ")" << std::endl;
}

void Armor::useItem(Unit &unit)
{
   unit.setDefense(unit.getDefense() + static_cast<int>(getScaledStat()));
   for (auto effect : getEffects())
   {
      if (effect)
         effect->apply(unit, unit);
   }
}
void Armor::unuseItem(Unit &unit)
{
   unit.setDefense(unit.getDefense() - static_cast<int>(getScaledStat()));
   for (auto effect : getEffects())
   {
      if (effect)
         effect->remove(unit, unit);
   }
}
// std::unique_ptr<Item> Armor::clone() const
// {
//    return std::make_unique<Armor>(*this);
// }
