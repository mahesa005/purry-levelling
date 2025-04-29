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
   slots["WEAPON"] = nullptr;
   slots["ARMOR_HEAD"] = nullptr;
   slots["ARMOR_BODY"] = nullptr;
   slots["ARMOR_FOOT"] = nullptr;
   slots["PENDANT"] = nullptr;
}

void Equipment::equipItem(const std::string &slot, std::unique_ptr<Item> item, Unit &unit)
{
   if (slots.find(slot) == slots.end())
   {
      std::cerr << "Invalid slot: " << slot << std::endl;
      return;
   }
   // Tambahkan efek item baru ke unit
   item->useItem(unit);

   // Ganti item lama
   slots[slot] = std::move(item);
}

void Equipment::unequipItem(const std::string &slot, std::unique_ptr<Item> item, Unit &unit)
{
   auto it = slots.find(slot);
   if (it != slots.end() && it->second)
   {
      item->unuseItem(unit); // Hapus efek dari unit
      it->second.reset();    // Hapus item dari slot
   }
}

Item *Equipment::getItem(const std::string &slot) const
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
   // Display items in the specified format
   std::cout << "WEAPON " << (slots.at("Weapon") ? slots.at("Weapon")->getItemID() : "-") << "\n";
   std::cout << "ARMOR_HEAD " << (slots.at("Armor_Head") ? slots.at("Armor_Head")->getItemID() : "-") << "\n";
   std::cout << "ARMOR_BODY " << (slots.at("Armor_Body") ? slots.at("Armor_Body")->getItemID() : "-") << "\n";
   std::cout << "ARMOR_FOOT " << (slots.at("Armor_Foot") ? slots.at("Armor_Foot")->getItemID() : "-") << "\n";
   std::cout << "PENDANT " << (slots.at("Pendant") ? slots.at("Pendant")->getItemID() : "-") << "\n";
}
