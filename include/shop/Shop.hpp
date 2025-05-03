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
#include "../include/inventory/Inventory.hpp"

template<typename T>
class Shop
{
protected:
   std::vector<ShopItem*> stocks;

public:
   Shop();
   ~Shop();
   
   // Shop Restocking
   void restock();
   void displayStock();
   void addStock(ShopItem* shopItem, int addedStock);
   
   // Item Rarity and Pricing
   //(handled di ShopItem)
   
   // Item Buying and Selling
   void buyItem(std::string itemID, Character& character, Inventory<T>& backpack, int stockAmount);
   void sellItem(T& item, Character& character, Inventory<T>& backpack, int stockAmount);
   
   // Accessor
   std::vector<ShopItem*>& getShopItem();
   
   // Item Grouping
   // Wait
};

#endif