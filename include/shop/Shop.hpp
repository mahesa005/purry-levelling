#ifndef SHOP_HPP
#define SHOP_HPP

#include <map>
#include <iostream>
#include <string>
#include <vector>
#include <tuple>
#include "../include/item/Item.hpp"
#include "../include/unit/character/Character.hpp"
#include "ShopItem.hpp"

class Shop
{
protected:
   std::vector<std::unique_ptr<ShopItem>> stocks;
   ShopItem *shopitem;

public:
   Shop();
   ~Shop() = default;

   // Shop Restocking
   void restock();
   void displayStock();
   void addStock(std::unique_ptr<ShopItem> shopItem, int addedStock);
   // Item Rarity and Pricin
   //(handled di ShopItem)
   // Item Buying and Selling
   std::unique_ptr<Item> buyItem(std::string itemID, Character &character);
   void sellItem(std::string itemID, Character &character);
   std::vector<std::unique_ptr<ShopItem>> *getShopItem;
   // Item Grouping
   // Wait
};

#endif
