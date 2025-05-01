#ifndef SHOP_HPP
#define SHOP_HPP

#include <map>
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include "../include/item/Item.hpp"

template <typename T>
class Shop
{
protected:
   std::map<std::string, std::vector<Item *>> stock;
   std::string itemName;
   std::string rarity;
   double basePrice = 1.0;
   int stockAmount;

public:
   Shop();
   ~Shop();

   void restock();
   void displayStock();
   void addStock(const std::string &name, Item *item);
   std::vector<std::pair<std::string, int>> exportShopData() const;

   std::unique_ptr<Item> buyItem(std::string_view itemID, double &playerGold);
   void sellItem(std::unique_ptr<Item> item, double &playerGold);
};

#endif