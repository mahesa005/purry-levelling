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
   if (stockAmount <= 0)
   {
      std::cout << "Jumlah stok harus lebih dari 0.\n";
      return;
   }

   int remaining = stockAmount;

   // Stack ke slot yang sudah isi item yang sama
   for (int row = 0; row < ROWS && remaining > 0; ++row)
   {
      for (int col = 0; col < COLS && remaining > 0; ++col)
      {
         if (backpack[row][col] == item && stackcount[row][col] < MAX_STACK)
         {
            int space = MAX_STACK - stackcount[row][col];
            int toAdd = std::min(space, remaining);
            stackcount[row][col] += toAdd;
            remaining -= toAdd;

            std::cout << "Item stacked " << toAdd << " di slot [" << row << ", " << col << "].\n";
         }
      }
   }

   // Masukkan ke slot selanjutnya kalo sisa
   for (int row = 0; row < ROWS && remaining > 0; ++row)
   {
      for (int col = 0; col < COLS && remaining > 0; ++col)
      {
         if (backpack[row][col] == nullptr)
         {
            int toAdd = std::min(MAX_STACK, remaining);
            backpack[row][col] = item;
            stackcount[row][col] = toAdd;
            remaining -= toAdd;

            std::cout << "Item ditambahkan " << toAdd << " pada slot kosong [" << row << ", " << col << "].\n";
         }
      }
   }

   // Kalau masih sisa, berarti inventory penuh
   if (remaining > 0)
   {
      std::cout << "Inventory penuh. Sisa item " << remaining << " tidak bisa ditambahkan.\n";
   }
}

template <typename T>
void Inventory<T>::removeItem(T *item, int stockAmount)
{
   if (stockAmount <= 0)
   {
      std::cout << "Jumlah stok harus lebih dari 0.\n";
      return;
   }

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

// template <typename T>
// T *Inventory<T>::useInventoryItem()
// {
//    displayGrid();
//    int row, col;
//    std::cout << "Pilih item yang ingin digunakan (row col): ";
//    std::cin >> row >> col;
//    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
//    {
//       std::cout << "Invalid slot selected.\n";
//       return null;
//    }
//    if (backpack[row][col] == nullptr)
//    {
//       std::cout << "Slot kosong.\n";
//       return;
//    }
//    if (stackcount[row][col] <= 0)
//    {
//       std::cout << "No items in this slot.\n";
//       return;
//    }
//    Potion *potion = dynamic_cast<Potion *>(backpack[row][col]);
//    if (potion)
//    {
//       removeItem(potion, 1); // Remove one item from the inventory
//    }
//    else
//    {
//       std::cout << "The selected item is not a potion.\n";
//    }
// }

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
template class Inventory<Item>;