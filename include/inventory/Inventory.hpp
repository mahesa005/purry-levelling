// #ifndef INVENTORY_HPP
// #define INVENTORY_HPP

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
   int row;
   int col;
   std::vector<std::vector<T *>> backpack;
   std::vector<std::vector<int>> stackcount;

public:
   Inventory();
   void addItem(T *item, int stockAmount);
   void removeItem(T *item, int stockAmount);
   Inventory<T> &operator+(T *item);
   void displayGrid() const;
   bool isFullStcaked() const;
   T *getItemBackpack(int row, int col) const { return backpack[row][col]; }
   int getStackCount(int row, int col) const { return stackcount[row][col]; }

//    // operator overloading+
//    // Exception dan Exception Handling
//    // Validasi penggunaan Item pada Inventory.
//    // Validasi Inventory penuh.
//    // Validasi lainnya jika diperlukan
//    // Contoh: Generic class atau function untuk meng-handle Item pada Inventory.
// };

// #endif
