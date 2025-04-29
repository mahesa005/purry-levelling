#ifndef EQUIPMENT_HPP
#define EQUIPMENT_HPP

#include <memory>
#include <string>
#include <map>
#include "../item/item.hpp"
#include "../unit/Unit.hpp"

class Equipment
{
private:
   std::map<std::string, std::unique_ptr<Item>> slots; // Slot: "Weapon", "Armor", "Pendant"
   std::string itemID;

public:
   Equipment();
   ~Equipment() = default;
   void equipItem(const std::string &slot, std::unique_ptr<Item> item, Unit &unit);
   // void addDamage();
   // void removeDamage();
   // void addDefense();
   // void removeDefense();
   void unequipItem(const std::string &slot, std::unique_ptr<Item> item, Unit &unit);
   Item *getItem(const std::string &slot) const;
   void display() const;
};

#endif