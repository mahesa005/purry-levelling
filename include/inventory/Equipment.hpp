#ifndef EQUIPMENT_HPP
#define EQUIPMENT_HPP

#include <memory>
#include <string>
#include <map>
#include "../item/item.hpp"
#include "../shop/ShopItem.hpp"
#include "../unit/Unit.hpp"
#include "../unit/character/Character.hpp"

class Equipment
{
private:
   Item *item;
   std::map<std::string, Item *> slots; // Slot: "Weapon", "Armor", "Pendant"
   std::string itemID;

public:
   Equipment();
   ~Equipment() = default;
   void equipItem(const std::string &slot, Item *item, Unit &unit);
   // void equipItem(const std::string &slot, Item *item, Character &Character);
   void unequipItem(const std::string &slot, Unit &unit);
   // void unequipItem(const std::string &slot, Character &character);
   Item *getItem(const std::string &slot) const;
   void display() const;
};

#endif