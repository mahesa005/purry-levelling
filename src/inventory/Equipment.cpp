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

Equipment::Equipment()
{
   slots["Weapon"] = nullptr;
   slots["Armor_Head"] = nullptr;
   slots["Armor_Body"] = nullptr;
   slots["Armor_Foot"] = nullptr;
   slots["Pendant"] = nullptr;
}

void Equipment::equipItem(std::unique_ptr<Item> item, Unit &unit)
{
   if (item->getType() == "Weapon")
   {
      slots["Weapon"] = std::move(item);
   }
   else if (item->getType() == "Pendant")
   {
      slots["Pendant"] = std::move(item);
   }
   else if (item->getType() == "Armor")
   {
      Armor *armor = dynamic_cast<Armor *>(item.get());
      if (armor->getArmorType() == "Head")
      {
         slots["Armor_Head"] = std::move(item);
      }
      else if (armor->getArmorType() == "Body")
      {
         slots["Armor_Body"] = std::move(item);
      }
      else if (armor->getArmorType() == "Legs")
      {
         slots["Armor_Foot"] = std::move(item);
      }
   }
}

void Equipment::unequipItem(const std::string &slot, Unit &unit)
{
   slots[slot] = nullptr;
}

Item* Equipment::getItem(const std::string &slot) const
{
   auto it = slots.find(slot);
   if (it != slots.end() && it->second)
   {
      return it->second.get();
   }
   return nullptr;
}

void Equipment::display() const
{
   std::cout << "WEAPON " << (slots.at("Weapon") ? slots.at("Weapon")->getItemID() : "-") << "\n";
   std::cout << "ARMOR_HEAD " << (slots.at("Armor_Head") ? slots.at("Armor_Head")->getItemID() : "-") << "\n";
   std::cout << "ARMOR_BODY " << (slots.at("Armor_Body") ? slots.at("Armor_Body")->getItemID() : "-") << "\n";
   std::cout << "ARMOR_FOOT " << (slots.at("Armor_Foot") ? slots.at("Armor_Foot")->getItemID() : "-") << "\n";
   std::cout << "PENDANT " << (slots.at("Pendant") ? slots.at("Pendant")->getItemID() : "-") << "\n";
}

std::string Equipment::getEquippedItemID(const std::string& slotName) const {
   if (slots.at(slotName)) {
       return slots.at(slotName)->getItemID();
   } else {
       return "-";
   }
}

void Equipment::setSlot(const std::string& slotName, std::unique_ptr<Item> item) {
   slots[slotName] = std::move(item);
}
