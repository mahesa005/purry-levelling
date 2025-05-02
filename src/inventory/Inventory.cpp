#include "../../include/inventory/Inventory.hpp"
#include "../../include/item/Item.hpp"
#include <iostream>
#include <iomanip>

template <typename T>
Inventory<T>::Inventory()
{
   backpack.resize(ROWS, std::vector<T *>(COLS, nullptr));
   stackcount.resize(ROWS, std::vector<int>(COLS, 0));
}
template <typename T>
void Inventory<T>::addItem(T *item, int stockAmount)
{
   // if (stockAmount > item->getStock())
   // {
   //    std::cout << "ga ada stock. Available stock: "
   //              << item->getStock() << "\n";
   //    return;
   // }

   for (int row = 0; row < ROWS; ++row)
   {
      for (int col = 0; col < COLS; ++col)
      {
         if (backpack[row][col] == nullptr)
         {

            backpack[row][col] = item;
            stackcount[row][col] = stockAmount;
            std::cout << "Item ditambahkan pada [" << row << ", " << col << "].\n";
            return;
         }
         else if (backpack[row][col] == item && stackcount[row][col] + stockAmount <= MAX_STACK)
         {

            stackcount[row][col] += stockAmount;
            std::cout << "Item stacked di slot [" << row << ", " << col << "].\n";
            return;
         }
      }
   }
   std::cout << "Ga ada yang kosong.\n";
}

template <typename T>
void Inventory<T>::removeItem(T *item, int stockAmount)
{
   for (int row = 0; row < ROWS; ++row)
   {
      for (int col = 0; col < COLS; ++col)
      {
         for (int col = 0; col < COLS; ++col)
         {

            if (backpack[row][col] == item)
            {
               if (stackcount[row][col] >= stockAmount)
               {
                  stackcount[row][col] -= stockAmount;
                  std::cout << item->getItemName() << " removed sebanyak " << stockAmount << " di slot ["
                            << row << "][" << col << "].\n";

                  if (stackcount[row][col] == 0)
                  {
                     backpack[row][col] = nullptr;
                     std::cout << "semua Item di removed dari [" << row << "][" << col << "].\n";
                  }

                  return;
               }
               else
               {
                  std::cout << "Ga cukup. Current stock: "
                            << stackcount[row][col] << std::endl;
                  return;
               }
            }
         }
      }
   }
   std::cout << "Item ketemu di invent";
}

template <typename T>
void Inventory<T>::displayGrid() const
{
   std::cout << "\n======================[Inventory]=======================\n";
   for (int row = 0; row < ROWS; ++row)
   {
      for (int col = 0; col < COLS; ++col)
      {
         if (backpack[row][col] != nullptr)
         {
            std::cout << "[" << backpack[row][col]->getItemID() << ":" << stackcount[row][col] << "]";
         }
         else
         {
            std::cout << std::setw(5) << std::left << "[Empty]";
         }
      }
      std::cout << "\n";
   }
   std::cout << "========================================================\n";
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
            addItem(item, 1); // Add a single item to the empty slot
            return *this;
         }
      }
   }
   std::cerr << "No available space for new item!" << std::endl;
   return *this;
}

template <typename T>
bool Inventory<T>::isFullStcaked() const
{
   // Check if all slots are full and stacked
   for (int row = 0; row < ROWS; ++row)
   {
      for (int col = 0; col < COLS; ++col)
      {
         if (backpack[row][col] == nullptr || stackcount[row][col] < MAX_STACK)
         {
            return false;
         }
      }
   }
   return true;
}

template class Inventory<Armor>;
template class Inventory<Weapon>;
template class Inventory<Potion>;
template class Inventory<Pendant>;
