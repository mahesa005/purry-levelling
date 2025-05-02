#include "../../include/inventory/Inventory.hpp"
#include "../../include/item/Item.hpp"
#include <iostream>
#include <iomanip>

template <typename T>
Inventory<T>::Inventory()
{
   for (int i = 0; i < ROWS; ++i)
   {
      for (int j = 0; j < COLS; ++j)
      {
         gridItem[i][j] = nullptr;
         gridCount[i][j] = 0;
      }
   }
}
template <typename T>
void Inventory<T>::addItem(T *item, int row, int col, int stockAmount)
{
   if (!item)
   {
      std::cout << "Cannot add null item\n";
      return;
   }
   if (row >= ROWS || col >= COLS)
   {
      std::cout << "Invalid position: (" << row << ", " << col << ")\n";
      return;
   }

   if (!gridItem[row][col])
   {
      gridItem[row][col] = item;
      gridCount[row][col] = stockAmount;
   }
   else if (gridItem[row][col]->isStackableWith(*item) && gridCount[row][col] + stockAmount <= MAX_STACK)
   {
      gridCount[row][col] += stockAmount;
   }
   else
   {
      std::cout << "Cannot add item: Slot occupied or stack full\n";
   }
}

template <typename T>
void Inventory<T>::removeItem(int row, int col, int count)
{
   if (row >= ROWS || col >= COLS || !gridItem[row][col] || count <= 0 || gridCount[row][col] < count)
   {
      std::cout << "Invalid removal\n";
      return;
   }

   gridCount[row][col] -= count;
   if (gridCount[row][col] == 0)
   {
      gridItem[row][col] = nullptr;
   }
}

template <typename T>
void Inventory<T>::displayGrid() const
{
   std::cout << "\n===================[Inventory Grid (4x8)]====================\n";
   for (size_t row = 0; row < ROWS; ++row)
   {
      for (size_t col = 0; col < COLS; ++col)
      {
         const auto &slot = grid[row][col];
         if (slot.first)
         {
            std::string display = "[" + slot.first->getItemID() + ":" + std::to_string(slot.second);
            display += "]";
            std::cout << std::setw(5) << std::left << display;
         }
         else
         {
            std::cout << std::setw(5) << std::left << "[Empty]";
         }
      }
      std::cout << "\n";
   }
   std::cout << "============================================================\n";
}

template <typename T>
Inventory<T> &Inventory<T>::operator+(T *item)
{
   // Find the first available slot to add an item
   for (int i = 0; i < row; ++i)
   {
      for (int j = 0; j < col; ++j)
      {
         if (backpack[i][j] == nullptr)
         {
            addItem(item, i, j, 1); // Add a single item to the empty slot
            return *this;
         }
      }
   }
   std::cerr << "No available space for new item!" << std::endl;
   return *this;
}

template class Inventory<Armor>;
template class Inventory<Weapon>;
template class Inventory<Potion>;
template class Inventory<Pendant>;
