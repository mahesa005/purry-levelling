// // WEAPON <ITEM ID>
// // ARMOR_HEAD <ITEM ID>
// // ARMOR_BODY <ITEM ID>
// // ARMOR_FOOT <ITEM ID>
// // PENDANT <ITEM ID>

// #include "../../include/inventory/Equipment.hpp"
// #include "../../include/item/Armor.hpp"
// #include "../../include/item/Pendant.hpp"
// #include "../../include/item/Weapon.hpp"
// #include <iostream>
// #include <stdexcept>

// void Equipment::equipItem(std::unique_ptr<Item> item, Unit &unit)
// {
//    std::string slot;
//    if (dynamic_cast<Weapon *>(item.get()))
//    {
//       slot = "Weapon";
//    }
//    else if (dynamic_cast<Pendant *>(item.get()))
//    {
//       slot = "Pendant";
//    }
//    else if (auto *armor = dynamic_cast<Armor *>(item.get()))
//    {
//       slot = armor->getArmorType();
//    }
//    else
//    {
//       throw std::invalid_argument("Tipe item tidak valid untuk equipment: " + item->getItemName());
//    }

//    if (slots[slot])
//    {
//       unequipItem(slot, unit);
//    }
//    item->applyEffects(unit);
//    slots[slot] = std::move(item);
//    std::cout << "Equipped " << slots[slot]->getItemName() << " to " << slot << "\n";
// }

// void Equipment::unequipItem(const std::string &slot, Unit &unit)
// {
//    if (slots.find(slot) == slots.end())
//    {
//       throw std::invalid_argument("Slot tidak valid: " + slot);
//    }
//    if (slots[slot])
//    {
//       slots[slot]->removeEffects(unit);
//       std::cout << "Unequipped " << slots[slot]->getItemName() << " from " << slot << "\n";
//       slots[slot] = nullptr;
//    }
// }

// std::unique_ptr<Item> Equipment::getItem(const std::string &slot)
// {
//    if (slots.find(slot) == slots.end())
//    {
//       return nullptr;
//    }
//    return std::move(slots[slot]);
// }

// void Equipment::display() const noexcept
// {
//    std::cout << "Equipment:\n";
//    for (const auto &[slot, item] : slots)
//    {
//       if (item)
//       {
//          std::cout << slot << ": " << item->getItemName() << " (ID: " << item->getItemID() << ")\n";
//       }
//       else
//       {
//          std::cout << slot << ": Empty\n";
//       }
//    }
//    std::cout << "----------------------------\n";
// }