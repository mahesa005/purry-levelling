#ifndef POTION_HPP
#define POTION_HPP

#include "Item.hpp"

class Potion : public Item
{

protected:
   int heal;
   int damageBonus;

public:
   Potion(std::string itemID, std::string itemName, std::string rarity, double baseStat, const std::vector<std::string> &effectNames);
   void display() const override;
   void useItem(Unit &unit) override;
   double getScaledStat() const override;
};

#endif