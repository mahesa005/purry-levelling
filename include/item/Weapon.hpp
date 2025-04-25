#ifndef WEAPON_HPP
#define WEAPON_HPP

#include "item.hpp"

class Weapon : public Item
{
public:
   Weapon(std::string itemID, std::string itemName, std::string rarity, int base_attack);
   void display() const override;
   void useItem() override;
   double getScaledStat() const override;
};

#endif