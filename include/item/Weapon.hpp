#ifndef WEAPON_HPP
#define WEAPON_HPP

#include "item.hpp"

class Weapon : public Item
{
protected:
   int damageBonus;

public:
   Weapon(std::string itemID, std::string itemName, std::string rarity, int damageBonus, const std::vector<std::string> &effectNames);
   void display() const override;
   void useItem(Unit &unit) override;
   double getScaledStat() const override;
};

#endif