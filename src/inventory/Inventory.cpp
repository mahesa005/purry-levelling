#include "../../include/inventory/Inventory.hpp"
#include "../../include/item/Item.hpp"
#include <iostream>
#include <iomanip>

template <typename T>
Inventory<T>::Inventory()
{
   for (auto &row : grid)
   {
      for (auto &slot : row)
      {
         slot = std::make_pair(std::unique_ptr<T>(nullptr), 0);
      }
   }
}

template <typename T>
void Inventory<T>::addItem(std::unique_ptr<T> item, size_t row, size_t col)
{
   if (!item)
   {
      std::cout << "Cannot add null item" << std::endl;
      return;
   }
   if (row >= ROWS || col >= COLS)
   {
      std::cout << "Invalid grid position: (" + std::to_string(row) + ", " + std::to_string(col) + ")" << std::endl;
      return;
   }

   Slot &slot = grid[row][col];
   if (!slot.first)
   {
      slot.first = std::move(item);
      slot.second = 1; // 1 diganti stoknya
      return;
      std::cout << "item berhasil ditambahkan slot (" << "," << row << "," << ")" << std::endl;
   }
   else if (slot.first->getItemID() == item->getItemID() && slot.second < MAX_STACK)
   {
      slot.second++; // slot.seconndnya tambahin += stock yang dimasukkin
      std::cout << "item berhasil ditambahkan slot (" << "," << row << "," << ")" << std::endl;
   }
   else
   {
      std::cout << "Cannot add item to slot (" + std::to_string(row) + ", " + std::to_string(col) + "): slot occupied or stack limit reached" << std::endl;
   }
}

template <typename T>
void Inventory<T>::removeItem(size_t row, size_t col, int count)
{
   if (row >= ROWS || col >= COLS)
   {
      std::cout << "Invalid grid position: (" + std::to_string(row) + ", " + std::to_string(col) + ")";
   }
   if (count <= 0)
   {
      std::cout << "Invalid count: " + std::to_string(count);
   }

   Slot &slot = grid[row][col];
   if (!slot.first)
   {
      std::cout << "No item at position: (" + std::to_string(row) + ", " + std::to_string(col) + ")";
   }
   if (slot.second < count)
   {
      std::cout << "Not enough items at position: (" + std::to_string(row) + ", " + std::to_string(col) + ")";
   }

   slot.second -= count;
   if (slot.second == 0)
   {
      slot.first.reset();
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
Inventory<T> &Inventory<T>::operator+(std::unique_ptr<T> item)
{
   if (!item)
   {
      std::cout << "Cannot add null item";
   }

   for (size_t row = 0; row < ROWS; ++row)
   {
      for (size_t col = 0; col < COLS; ++col)
      {
         auto &slot = grid[row][col];
         if (slot.first && slot.first->getItemID() == item->getItemID() && slot.second < MAX_STACK)
         {
            slot.second++;
            return *this;
         }
      }
   }
   for (size_t row = 0; row < ROWS; ++row)
   {
      for (size_t col = 0; col < COLS; ++col)
      {
         auto &slot = grid[row][col];
         if (!slot.first)
         {
            slot.first = std::move(item);
            slot.second = 1;
            return *this;
         }
      }
   }

   std ::cout << "Inventory is full";
}

template class Inventory<Armor>;
template class Inventory<Weapon>;
template class Inventory<Potion>;
template class Inventory<Pendant>;
