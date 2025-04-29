#ifndef PENDANT_HPP
#define PENDANT_HPP

#include "Item.hpp"

class Pendant : public Item
{
public:
   Pendant(std::string itemID, std::string itemName, std::string rarity, double baseStat, const std::vector<std::string> &effectNames);
   void display() const override;
   void useItem(Unit &unit) override;
   void unuseItem(Unit &unit) override;
   double getScaledStat() const override;
};

#endif
