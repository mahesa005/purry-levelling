#ifndef PENDANT_HPP
#define PENDANT_HPP

#include "item.hpp"

class Pendant : public Item
{
public:
   Pendant(std::string itemID, std::string itemName, std::string rarity, int base_attack);
   void display() const override;
   void useItem() override;
   double getScaledStat() const override;
};

#endif

