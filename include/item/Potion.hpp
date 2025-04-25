#ifndef POTION_HPP
#define POTION_HPP

#include "item.hpp"

class Potion : public Item
{
public:
   Potion(std::string itemID, std::string itemName, std::string rarity, int base_attack);
   void display() const override;
   void useItem() override;
   double getScaledStat() const override;
};

#endif