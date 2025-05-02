// #ifndef SHOP_HPP
// #define SHOP_HPP

// #include <map>
// #include <iostream>
// #include <string>
// #include <vector>
// #include <tuple>
// #include "../include/item/Item.hpp"
// #include "../include/unit/character/Character.hpp"
// #include "ShopItem.hpp"
// #include "../include/inventory/Inventory.hpp"

// class Shop
// {
// protected:
//    std::vector<ShopItem *> stocks;
//    ShopItem *shopitem;

// public:
//    Shop();
//    ~Shop() = default;

//    // Shop Restocking
//    void restock();
//    void displayStock();
//    void addStock(ShopItem *shopItem, int addedStock);
//    // Item Rarity and Pricin
//    //(handled di ShopItem)
//    // Item Buying and Selling
//    void buyItem(std::string itemID, Character &character, Inventory<Item> &backpack, int stockAmount);
//    void sellItem(std::string itemID, Character &character, Inventory<Item> &backpack, int stockAmount);
//    std::vector<ShopItem *> &getShopItem();
//    // Item Grouping
//    // Wait
// };

// #endif
