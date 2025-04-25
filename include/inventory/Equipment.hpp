#ifndef EQUIPMENT_HPP
#define EQUIPMENT_HPP

#include <memory>
#include <string>
#include <unordered_map>
#include "../item/item.hpp"

class Equipment
{
private:
   std::unordered_map<std::string, std::unique_ptr<Item>> slots; // Slot: "Weapon", "Armor", "Pendant"

public:
   Equipment();
   void equipItem(std::unique_ptr<Item> item, Unit &unit);
   void unequipItem(const std::string &slot, Unit &unit);
   void display() const;
   std::unique_ptr<Item> getItem(const std::string &slot) const;
};

#endif