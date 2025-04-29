#include "../../include/shop/Shop.hpp"
#include <fstream>
#include <sstream>

template <typename T>
Shop<T>::Shop()
{
   restock(); // Inisialisasi apapun yang perlu di sini
}

template <typename T>
Shop<T>::~Shop()
{
   // Bersihkan memory yang digunakan (kalau ada)
   for (auto &pair : stock)
   {
      for (Item *item : pair.second)
      {
         delete item; // Karena pakai raw pointer, harus di-delete
      }
   }
}

template <typename T>
void Shop<T>::addStock(const std::string &name, std::unique_ptr<Item> item)
{
   stock[itemID].push_back(std::move(item));
}

template <typename T>
void Shop<T>::restock()
{
   // Kosongkan stok sebelum restock
   stock.clear();

   // Tambahkan item ke stok
   for (const auto &stockItem : stockItems)
   {
      std::string itemID = stockItem.itemName.substr(0, 3);
      for (int i = 0; i < stockItem.stockAmount; ++i)
      {
      }
   }
}

// Display stock
template <typename T>
void Shop<T>::displayStock()
{
   std::cout << "Shop Stock:\n";
   for (const auto &pair : stock)
   {
      std::cout << "Item Name: " << pair.first << "\n";
      std::cout << "Quantity: " << pair.second.size() << "\n";
   }
}

// Buying item
template <typename T>
std::unique_ptr<Item> Shop<T>::buyItem(std::string_view itemID, double &playerGold)
{
   auto it = stock.find(std::string(itemID));
   if (it == stock.end() || it->second.empty())
   {
      std::cout << "Item not available!\n";
      return nullptr;
   }

   Item *item = it->second.back();
   double price = item->getBuyPrice(basePrice);
   if (playerGold < price)
   {
      std::cout << "Not enough gold!\n";
      return nullptr;
   }

   playerGold -= price;
   it->second.pop_back();

   std::cout << "Bought item: " << item->getItemName() << " for " << price << " gold.\n";

   return std::unique_ptr<Item>(item);
}

// Selling item
template <typename T>
void Shop<T>::sellItem(std::unique_ptr<Item> item, double &playerGold)
{
   if (!item)
   {
      std::cout << "Invalid item.\n";
      return;
   }

   double sellPrice = item->getSellPrice(basePrice);
   playerGold += sellPrice;

   stock[item->getItemName()].push_back(item.release());

   std::cout << "Sold item for " << sellPrice << " gold.\n";
}

// Explicit template instantiation (wajib kalau pisah .cpp & .hpp)
template class Shop<int>;

// Misalnya mau Shop<int>, nanti bisa ganti sesuai penggunaan
// // #<Item Name> <Item Rarity> <Base Price> <Stock>
// // Excalibur S 5000 1
// // Dragon_Armor A 3000 2
// // Mana_Potion C 500 10
// // Phoenix_Pendant B 2000 3
// // Healing_Potion D 300 15
// // Iron_Sword E 150 5
