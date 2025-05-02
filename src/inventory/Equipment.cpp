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

void Equipment::unequipItem(const std::string &slot, Unit &unit)
{
   auto it = slots.find(slot);
   if (it != slots.end() && it->second)
   {
      it->second->unuseItem(unit); // hilangkan efek
      it->second.reset();          // hapus item dari map (unique_ptr)
      std::cout << "Unequipped " << slot << std::endl;
   }
   else
   {
      std::cout << "No item equipped in slot: " << slot << std::endl;
   }
}

void Equipment::unequipItem(const std::string &slot, Character &character)
{
   if (slots.find(slot) == slots.end() || !slots[slot])
   {
      std::cout << "No item equipped in slot: " << slot << std::endl;
      return;
   }

   // Menghapus efek dari karakter
   slots[slot]->unuseItem(character);

   // Lepaskan item
   slots[slot].reset();

   std::cout << "Unequipped item from slot: " << slot << std::endl;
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
   std::cout << "=== Equipped Items ===" << std::endl;
   for (const auto &pair : slots)
   {
      std::cout << pair.first << " : ";
      if (pair.second)
      {
         std::cout << pair.second->getItemName();
      }
      else
      {
         std::cout << "None";
      }
      std::cout << std::endl;
   }
}
