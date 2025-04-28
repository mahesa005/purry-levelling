#ifndef ARMOR_HPP
#define ARMOR_HPP

#include "../../include/item/Item.hpp"

enum class ArmorType
{
   Head,
   Body,
   Leg
};
std::string_view toString(ArmorType armorType) noexcept;

class Armor : public Item
{
protected:
   std::string armorType;
   int ArmorDefense;

public:
   Armor(std::string itemID, std::string itemName, std::string rarity, std::string armorType, int ArmorDefence);
   void display() const override;
   void useItem(Unit &unit) override;
   double getScaledStat() const override;
};

#endif