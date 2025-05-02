#ifndef WEAPON_HPP
#define WEAPON_HPP

#include "Item.hpp"

class Weapon : public Item
{
public:
   Weapon(std::string itemID, std::string itemName, std::string rarity, double baseStat, std::vector<Effect *> effects);
   ~Weapon();
   void displayItem() const override;
   void useItem(Unit &unit) override;
   void useItem(Unit &unit, Unit &target) override;
   void unuseItem(Unit &unit) override;
   void unuseItem(Unit &unit, Unit &target) override;
   double getScaledStat() const override;
   // std::unique_ptr<Item> clone() const override;
};

#endif