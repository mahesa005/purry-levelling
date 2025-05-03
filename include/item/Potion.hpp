#ifndef POTION_HPP
#define POTION_HPP

#include "Item.hpp"

class Potion : public Item
{

protected:
   int heal;
   int damageBonus;

public:
   Potion(std::string itemID, std::string itemName, std::string rarity, double baseStat, std::vector<Effect *> effects);
   ~Potion();
   void displayItem() const override;
   void useItem(Unit &unit) override;
   double getScaledStat() const override;
   virtual void unuseItem(Unit &unit);
   // std::unique_ptr<Item> clone() const override;
}

;

#endif