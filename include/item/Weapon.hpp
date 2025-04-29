#ifndef WEAPON_HPP
#define WEAPON_HPP

#include "Item.hpp"

class Weapon : public Item
{
public:
   Weapon(std::string itemID, std::string itemName, std::string rarity, double baseStat, const std::vector<std::string> &effects);
   void display() const override;
   void useItem(Unit &unit) override;
   void unuseItem(Unit &unit) override;
   double getScaledStat() const override;
};

#endif