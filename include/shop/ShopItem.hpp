#ifndef SHOP_HPP
#define SHOP_HPP

#include <vector>
#include <memory>
#include "../../include/item/Item.hpp"
#include "../../include/item/Armor.hpp"
#include "../../include/item/Weapon.hpp"
#include "../../include/item/Pendant.hpp"
#include "../../include/item/Potion.hpp"

class ShopItem : public Item
{
private:
   double basePrice;
   int stock;
   std::unique_ptr<Item> item;

public:
   ShopItem(std::string itemName, std::string rarity, double basePrice, int stock);
   ~ShopItem();
   double getbasePrice() { return basePrice; }
   int getStock() { return stock; }
   void setStock(int stock);
   double getBuyPrice(double basePrice) const;
   double getSellPrice(double basePrice) const;
};

#endif