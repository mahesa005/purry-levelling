#ifndef INVENTORY_HPP
#define INVENTORY_HPP

#include <string>
#include "../include/item/Item.hpp"
#include "../include/shop/ShopItem.hpp"
#include "../include/item/Armor.hpp"
#include "../include/item/Weapon.hpp"
#include "../include/item/Pendant.hpp"
#include "../include/item/Potion.hpp"
#include <array>
#include <optional>
#include <memory>
#include <string>
#include <vector>
#include <tuple>
#include <unordered_map>

constexpr int ROWS = 4;
constexpr int COLS = 8;
constexpr int MAX_STACK = 64;

template <typename T>
class Inventory
{
protected:
   using Slot = std::pair<std::unique_ptr<T>, int>;

public:
   std::array<std::array<Slot, COLS>, ROWS> grid;
   Inventory();
   void addItem(std::unique_ptr<T> item, size_t row, size_t col);
   void removeItem(size_t row, size_t col, int count);
   Inventory<T> &operator+(std::unique_ptr<T> item);
   void displayGrid() const;
   bool isFull() const;

   // operator overloading+
   // Exception dan Exception Handling
   // Validasi penggunaan Item pada Inventory.
   // Validasi Inventory penuh.
   // Validasi lainnya jika diperlukan
   // Contoh: Generic class atau function untuk meng-handle Item pada Inventory.
};

#endif
