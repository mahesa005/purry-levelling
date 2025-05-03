#include "../../include/shop/Shop.hpp"
#include "../../include/shop/ShopItem.hpp"
#include "../../include/item/Armor.hpp"
#include "../../include/item/Weapon.hpp"
#include "../../include/item/Pendant.hpp"
#include "../../include/item/Potion.hpp"

template <typename T>
Shop<T>::Shop()
{
   restock();
   std::cout << "Shop restocked." << std::endl;
}

template <typename T>
Shop<T>::~Shop()
{
   for (auto& item : stocks) {
      delete item;
   }
   stocks.clear();
}

template <typename T>
void Shop<T>::restock()
{
   for (auto& item : stocks) {
      delete item;
   }
   stocks.clear();
}

template <typename T>
void Shop<T>::displayStock()
{
   std::cout << "\n=== Inventaris Toko ===" << std::endl;
   if (stocks.empty())
   {
      std::cout << "Toko kehabisan stok!" << std::endl;
      return;
   }

   for (size_t i = 0; i < stocks.size(); i++)
   {
      ShopItem* shopItem = stocks[i];
      if (!shopItem) continue;
      
      Item* item = shopItem->getItem();
      if (!item) continue;
      
      std::string itemID = item->getItemID();
      double price = shopItem->getBuyPrice(shopItem->getbasePrice());
      int stockAmount = shopItem->getStock();
      
      std::cout << "ID: " << itemID
                << " | Harga: " << price
                << " | Stok: " << stockAmount << std::endl;
   }
   std::cout << "===================" << std::endl;
}

template <typename T>
void Shop<T>::addStock(ShopItem *shopItem, int addedStock)
{
   if (!shopItem || !shopItem->getItem()) return;
   
   bool found = false;
   for (auto &existingItem : stocks)
   {
      if (!existingItem || !existingItem->getItem()) continue;
      
      if (existingItem->getItem()->getItemID() == shopItem->getItem()->getItemID())
      {
         existingItem->addStock(addedStock);
         found = true;
         return;
      }
   }
   if (!found)
   {
      shopItem->setStock(addedStock);
      stocks.push_back(shopItem);
   }
}

template <typename T>
void Shop<T>::buyItem(std::string itemID, Character &character, Inventory<T> &backpack, int stockAmount)
{
   ShopItem *itemToBuy = nullptr;
   for (auto &item : stocks)
   {
      if (!item || !item->getItem()) continue;
      
      if (item->getItem()->getItemID() == itemID)
      {
         itemToBuy = item;
         break;
      }
   }

   if (!itemToBuy || !itemToBuy->getItem()) 
   {
      std::cout << "Item tidak tersedia di toko." << std::endl;
      return;
   }

   if (character.getCharacterGold() >= itemToBuy->getBuyPrice(itemToBuy->getbasePrice()))
   {
      if (itemToBuy->getStock() > 0)
      {
         if (itemToBuy->getStock() < stockAmount) 
         {
            std::cout << "Stok tidak cukup. Tersedia: " << itemToBuy->getStock() << std::endl;
            return;
         }
         
         itemToBuy->setStock(itemToBuy->getStock() - stockAmount);
         character.setCharacterGold(character.getCharacterGold() - itemToBuy->getBuyPrice(itemToBuy->getbasePrice()));
         
         T* typedItem = dynamic_cast<T*>(itemToBuy->getItem());
         if (typedItem) 
         {
            backpack.addItem(typedItem, stockAmount);
            std::cout << "Purchased " << itemID << " for " << itemToBuy->getBuyPrice(itemToBuy->getbasePrice()) << " gold." << std::endl;
         } 
         else 
         {
            std::cout << "Error: Item type mismatch." << std::endl;
         }
      }
      else
      {
         std::cout << "Sorry, " << itemID << " is out of stock." << std::endl;
      }
   }
   else
   {
      std::cout << "Not enough gold or item not available in stock!" << std::endl;
   }
}

template <typename T>
void Shop<T>::sellItem(T &item, Character &character, Inventory<T> &backpack, int stockAmount)
{
   if (stockAmount <= 0)
   {
      std::cout << "Jumlah yang dijual harus lebih dari 0.\n";
      return;
   }

   int totalAvailable = 0;
   for (int row = 0; row < ROWS; ++row)
   {
      for (int col = 0; col < COLS; ++col)
      {
         T *slotItem = backpack.getItemBackpack(row, col);
         if (slotItem && slotItem->getItemID() == item.getItemID())
         {
            totalAvailable += backpack.getStackCount(row, col);
         }
      }
   }

   if (totalAvailable < stockAmount)
   {
      std::cout << "Item tidak cukup di inventory untuk dijual!\n";
      return;
   }

   ShopItem *itemToSell = nullptr;
   for (auto &stock : stocks)
   {
      if (!stock || !stock->getItem()) continue;
      
      if (stock->getItem()->getItemID() == item.getItemID())
      {
         itemToSell = stock;
         break;
      }
   }

   if (!itemToSell)
   {
      try {
         double basePrice = 100;
         itemToSell = new ShopItem(basePrice, 0, &item);
         stocks.push_back(itemToSell);
      } catch (const std::exception&) {
         std::cout << "Error saat mencoba menjual item." << std::endl;
         return;
      }
   }

   backpack.removeItem(&item, stockAmount);
   character.setCharacterGold(character.getCharacterGold() + itemToSell->getSellPrice(itemToSell->getbasePrice()));
   itemToSell->addStock(stockAmount);

   std::cout << "Sold " << item.getItemID() << " for "
             << itemToSell->getSellPrice(itemToSell->getbasePrice()) << " gold.\n";
}

template <typename T>
std::vector<ShopItem *> &Shop<T>::getShopItem()
{
   return stocks;
}

template class Shop<Item>;
template class Shop<Weapon>;
template class Shop<Armor>;
template class Shop<Potion>;
template class Shop<Pendant>;