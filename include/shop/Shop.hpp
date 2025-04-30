#ifndef SHOP_HPP
#define SHOP_HPP

#include <map>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <tuple>
#include "../include/item/Item.hpp"
#include "../include/unit/character/Character.hpp"

class Shop
{
protected:
   std::vector<Item *> item;
   std::vector<Weapon> weapon;

public:
   Shop();
   ~Shop() = default;

   // Shop Restocking
   void restock();
   void displayStock();
   void addStock(std::vector<Item *> item);
   // Item Rarity and Pricin
   // Item Buying and Selling
   std::unique_ptr<Item> buyItem(std::string_view itemID, Character &character);
   void sellItem(std::unique_ptr<Item> item, Character &character);
   // Item Grouping
};

#endif

// #<Item Name> <Item Rarity> <Base Price> <Stock>
// Excalibur S 5000 1
// Dragon_Armor A 3000 2
// Mana_Potion C 500 10
// Phoenix_Pendant B 2000 3
// Healing_Potion D 300 15
// Iron_Sword E 150 5
