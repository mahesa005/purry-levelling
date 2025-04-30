#ifndef EQUIPMENT_HPP
#define EQUIPMENT_HPP

#include <memory>
#include <string>
#include <unordered_map>
#include "../item/item.hpp"
#include "../unit/Unit.hpp"

class Equipment
{
private:
   std::unordered_map<std::string, std::unique_ptr<Item>> slots; // Slot: "Weapon", "Armor", "Pendant"
   std::string itemName;

public:
   Equipment();
   ~Equipment() = default;
   void equipItem(std::unique_ptr<Item> item, Unit &unit);
   // void addDamage();
   // void removeDamage();
   // void addDefense();
   // void removeDefense();
   void unequipItem(const std::string &slot, Unit &unit);
   std::unique_ptr<Item> getItem(const std::string &slot);
   void display() const;
   std::string getEquippedItemID(const std::string& slotName) const;
   void setSlot(const std::string& slotName, std::unique_ptr<Item> item);
};

#endif