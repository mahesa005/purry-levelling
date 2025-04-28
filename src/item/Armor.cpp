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
Armor::Armor(std::string itemID, std::string itemName, std::string rarity, std::string armorType, int ArmorDefence)
    : Item(std::move(itemID), std::move(itemName), std::move(rarity), false), armorType(std::move(armorType)), ArmorDefense(ArmorDefense)
{
   if (armorType != "Head" && armorType != "Body" && armorType != "Leg")
   {
      throw std::invalid_argument("Tipe armor tidak valid: " + armorType);
   }
   initializeEffects({"healByStrength"});
}

void Armor::display() const
{
   std::cout << "Armor: " << itemName << " (ID: " << itemID << ")\n"
             << "Rarity: " << rarity << "\n"
             << "Type: " << armorType << "\n"
             << "Defense: " << ArmorDefense << "\n"
             << "Buy Price: " << getBuyPrice() << "\n"
             << "Sell Price: " << getSellPrice() << "\n"
             << "Effects:\n";
   if (effects.empty())
   {
      std::cout << "  None\n";
   }
   else
   {
      for (const auto &effect : effects)
      {
         std::cout << "  - " << effects->getName() << " (Duration: " << effects->getRemainingDuration() << ")\n";
      }
   }
   std::cout << "----------------------------\n";
}

void Armor::useItem(Unit &unit)
{
   std::cout << "Armor " << itemName << " harus di-equip untuk digunakan!\n";
}

double Armor::getScaledStat() const
{
   return static_cast<double>(ArmorDefense);
}