#ifndef PENDANT_HPP
#define PENDANT_HPP

#include "Item.hpp"

class Pendant : public Item
{

protected:

public:
   Pendant(std::string itemID, std::string itemName, std::string rarity, double baseStat, std::vector<Effect *> effects);
   ~Pendant();
   void displayItem() const override;
   void useItem(Unit &unit) override;
   void unuseItem(Unit &unit) override;
   double getScaledStat() const override;
   // std::unique_ptr<Item> clone() const override;
};

#endif
