#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include <string>
#include "../include/item/Item.hpp"
#include <array>
#include <optional>
#include <memory>
#include <string>
#include <vector>
#include <tuple>
#include <unordered_map>

class Inventory
{
private:
   static const int ROWS = 4;
   static const int COLS = 8;
   static const int MAX_STACK = 64;

   struct ItemSlot
   {
      std::string itemID;
      int count;
      ItemSlot() : itemID(""), count(0) {}
      ItemSlot(std::string id, int c) : itemID(std::move(id)), count(c) {}
   };

   std::array<std::array<ItemSlot, COLS>, ROWS> grid;
   std::optional<std::unique_ptr<Item>> equippedWeapon;
   std::optional<std::unique_ptr<Item>> equippedHeadArmor;
   std::optional<std::unique_ptr<Item>> equippedBodyArmor;
   std::optional<std::unique_ptr<Item>> equippedLegArmor;
   std::optional<std::unique_ptr<Item>> equippedPendant;

public:
   Inventory();
   ~Inventory() = default;
   bool addItem(std::unique_ptr<Item> item, size_t row, size_t col);
   void removeItem(size_t row, size_t col, int count);
   Inventory &operator+(std::unique_ptr<Item> item);
   void equipItem(const std::string &itemID);
   void displayGrid() const;
   void displayEquipped() const;
   
   // operator overloading+
   // Exception dan Exception Handling
   // Validasi penggunaan Item pada Inventory.
   // Validasi Inventory penuh.
   // Validasi lainnya jika diperlukan
   // Contoh: Generic class atau function untuk meng-handle Item pada Inventory.
};

#endif
