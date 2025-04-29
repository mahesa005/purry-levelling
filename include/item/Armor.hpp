#ifndef ARMOR_HPP
#define ARMOR_HPP

#include "Item.hpp"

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

public:
   Armor(std::string itemID, std::string itemName, std::string rarity, double baseStat, const std::vector<std::string> &effects);
   void display() const override;
   void useItem(Unit &unit) override;
   void unuseItem(Unit &unit) override;
   string getArmorType() const;
   double getScaledStat() const override;
};

#endif