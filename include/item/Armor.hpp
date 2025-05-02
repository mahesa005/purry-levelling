#ifndef ARMOR_HPP
#define ARMOR_HPP

#include "Item.hpp"
#include "../include/unit/Unit.hpp"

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
   Armor(std::string itemID, std::string itemName, std::string rarity, double baseStat, std::vector<Effect *> effects);
   ~Armor();
   void displayItem() const override;
   void useItem(Unit &unit) override;
   void unuseItem(Unit &unit) override;
   std::string getArmorType() const;
   double getScaledStat() const override;
   // std::unique_ptr<Item> clone() const override;
};

#endif