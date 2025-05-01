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
   std::unordered_map<std::string, std::unique_ptr<Item>> slots; // Slot: "WEAPON", "ARMOR_HEAD", etc.

public:
   Equipment();
   void equipItem(std::unique_ptr<Item> item, Unit &unit);
   ~Equipment() = default;

   void equipItem(const std::string &slot, std::unique_ptr<Item> item, Unit &unit);
   void unequipItem(const std::string &slot, Unit &unit);

   Item* getItem(const std::string &slot) const;

   void display() const;
   std::string getEquippedItemID(const std::string& slotName) const;
   void setSlot(const std::string& slotName, std::unique_ptr<Item> item);
};

#endif
