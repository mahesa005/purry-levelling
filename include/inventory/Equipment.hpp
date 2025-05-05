#ifndef EQUIPMENT_HPP
#define EQUIPMENT_HPP

#include <memory>
#include <string>
#include <map>
#include "../item/Item.hpp"
#include "../shop/ShopItem.hpp"
#include "../unit/Unit.hpp"
#include "../unit/character/Character.hpp"

class Equipment
{
private:
   std::map<std::string, Item *> slots; // Slot: "Weapon", "Armor", "Pendant"

public:
   Equipment();
   ~Equipment() = default;
   void equipItem(const std::string &slot, Item *item, Unit &unit);
   void unequipItem(const std::string &slot, Unit &unit);
   Item *getItem(const std::string &slot) const;
   Item *getWeapon() const;
   Item *getArmorHead() const { return slots.at("ARMOR_HEAD"); }
   Item *getArmorBody() const { return slots.at("ARMOR_BODY"); }
   Item *getArmorFoot() const { return slots.at("ARMOR_FOOT"); }
   Item *getPendant() const { return slots.at("PENDANT"); }
   
   void display() const;
};

#endif