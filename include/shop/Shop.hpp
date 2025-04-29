// #ifndef SHOP_HPP
// #define SHOP_HPP

// #include <map>
// #include <iostream>
// #include <string>
// #include <string_view>
// #include <unordered_map>
// #include <vector>
// #include "../include/item/Item.hpp"

// template <typename T>
// class Shop
// {
// protected:
//    std::map<std::string, std::vector<std::unique_ptr<Item>>> stock; // Gunakan unique_ptr untuk kepemilikan aman
//    // std::unordered_map<ItemType, Collection<Item>> itemCollections;
//    std::string itemName;
//    std::string rarity;
//    double basePrice;
//    int stockAmount;

// public:
//    Shop();
//    ~Shop();

//    // Shop Restocking
//    void restock();
//    void displayStock();
//    void addStock(const std::string &name, std::unique_ptr<Item> item);
//    // Item Rarity and Pricing

//    // Item Buying and Selling
//    std::unique_ptr<Item> buyItem(std::string_view itemID, double &playerGold);
//    void sellItem(std::unique_ptr<Item> item, double &playerGold);
//    // Item Grouping
// };

// #endif

// // #<Item Name> <Item Rarity> <Base Price> <Stock>
// // Excalibur S 5000 1
// // Dragon_Armor A 3000 2
// // Mana_Potion C 500 10
// // Phoenix_Pendant B 2000 3
// // Healing_Potion D 300 15
// // Iron_Sword E 150 5
