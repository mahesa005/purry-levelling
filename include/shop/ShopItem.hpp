#ifndef SHOPITEM_HPP
#define SHOPITEM_HPP

#include <vector>
#include <memory>
#include "../../include/item/Item.hpp"
#include "../../include/item/Armor.hpp"
#include "../../include/item/Weapon.hpp"
#include "../../include/item/Pendant.hpp"
#include "../../include/item/Potion.hpp"
#include "../../include/unit/character/Character.hpp"

class ShopItem
{
protected:
   std::string rarity;
   double basePrice;
   int stock;
   Item *item;
   std::vector<std::unique_ptr<Item>> inventory;
   int amount;

public:
   ShopItem(double basePrice, int stock, Item *item);
   ~ShopItem();
   double getbasePrice() { return basePrice; }
   int getStock() { return stock; };
   void setStock(int stock);
   double getBuyPrice(double basePrice) const;
   double getSellPrice(double basePrice) const;
   bool operator==(std::unique_ptr<ShopItem> &other) const;
   Item *getItem() { return item; }
   void addStock(int amount);
   void removeStock(int amount);
   // Menambah item ke inventaris
   void addItem(std::unique_ptr<Item> shopitem, Character &Character);
   // Menghapus item dari inventaris berdasarkan ID
   std::unique_ptr<Item> removeItem(const std::string &itemID, Character &character);
};

#endif