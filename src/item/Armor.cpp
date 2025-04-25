#include "../../include/item/Armor.hpp"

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
Armor::Armor(std::string itemID, std::string itemName, std::string rarity, std::string armorType, int ArmorDefence) : Item(itemID, itemName, "Armor", rarity, baseAttack)
{
}
void Armor::display() const
{
}
void Armor::useItem()
{
}
double Armor::getScaledStat() const
{
}
