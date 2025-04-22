#define SHOP_HPP
#define SHOP_HPP

#include <map>
#include <iostream>
#include <string>
#include <vector>
#include "../include/item/Item.hpp"

class Shop
{
private:
   std::map<std::string, std::vector<Item *>> stock;

public:
   Shop();
   ~Shop();

   // Shop Restocking
   void restock();
   void displayStock();

   // Item Rarity and Pricing

   // Item Buying and Selling
   Item *buyItem();
   void sellItem();

   // Item Grouping
};