#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include <string>
#include "../include/item/Item.hpp"
#include "../include/item/Armor.hpp"
#include "../include/item/Weapon.hpp"
#include "../include/item/Pendant.hpp"
#include <array>
#include <optional>
#include <memory>
#include <string>
#include <vector>
#include <tuple>
#include <unordered_map>

struct BackpackSlot
{
   std::unique_ptr<Item> item;
   int quantity;

   BackpackSlot() : item(nullptr), quantity(0) {}
};

class Inventory
{
protected:
   static const int ROWS = 4;
   static const int COLS = 8;
   static const int MAX_STACK = 64;
   BackpackSlot backpack[ROWS][COLS];

   std::unique_ptr<Weapon> equippedWeapon;
   std::unique_ptr<Armor> equippedHeadArmor;
   std::unique_ptr<Armor> equippedBodyArmor;
   std::unique_ptr<Armor> equippedLegArmor;
   std::unique_ptr<Pendant> equippedPendant;

   struct ItemSlot
   {
      std::string itemID;
      int count;
      ItemSlot() : itemID(""), count(0) {}
      ItemSlot(std::string id, int c) : itemID(std::move(id)), count(c) {}
   };

   std::array<std::array<ItemSlot, COLS>, ROWS> grid;

public:
   Inventory();
   bool addItem(std::unique_ptr<Item> item, size_t row, size_t col);
   void removeItem(size_t row, size_t col, int count);
   Inventory &operator+(std::unique_ptr<Item> item);
   void equipItem(const std::string &itemID);
   void displayGrid() const;
   void displayEquipped() const;
   void setSlot(int row, int col, const std::string& itemId, int count);
   void setItemAt(int row, int col, const std::string& itemId, int count);

   const std::string& getItemIDAt(int row, int col) const;
   int getTotalStackAt(int row, int col) const;
   static int getRowCount();
   static int getColCount();
   static std::unique_ptr<Item> createItemFromID(const std::string& itemId);
   // operator overloading+
   // Exception dan Exception Handling
   // Validasi penggunaan Item pada Inventory.
   // Validasi Inventory penuh.
   // Validasi lainnya jika diperlukan
   // Contoh: Generic class atau function untuk meng-handle Item pada Inventory.
};

#endif
