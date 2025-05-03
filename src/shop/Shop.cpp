#include "../../include/shop/Shop.hpp"
#include "../../include/shop/ShopItem.hpp"
#include "../../include/item/Armor.hpp"
#include "../../include/item/Weapon.hpp"
#include "../../include/item/Pendant.hpp"
#include "../../include/item/Potion.hpp"

Shop::Shop()
{
   restock();
   std::cout << "Shop restocked." << std::endl;
}

Shop::~Shop()
{
}

void Shop::restock()
{
   stocks.clear();
   for (auto &shopItem : stocks)
   {
      shopItem->setStock(shopItem->getStock());
   }
}

void Shop::displayStock()
{
   std::cout << "\n=== Inventaris Toko ===" << std::endl;
   if (stocks.empty())
   {
      std::cout << "Toko kehabisan stok!" << std::endl;
      return;
   }

   for (const auto shopItem : stocks)
   {
      shopItem->getItem();
      std::cout << "ID: " << shopItem->getItem()->getItemID()
                << " | Harga: " << shopItem->getBuyPrice(shopItem->getbasePrice())
                << " | Stok: " << shopItem->getStock() << std::endl;
   }
   std::cout << "===================" << std::endl;
}

void Shop::addStock(ShopItem *shopItem, int addedStock)
{
   bool found = false;
   for (auto &existingItem : stocks)
   {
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
      stocks.push_back(std::move(shopItem));
   }
}

void Shop::buyItem(std::string itemID, Character &character, Inventory<Item> &backpack, int stockAmount)
{
   ShopItem *itemToBuy = nullptr;
   for (auto &item : stocks)
   {
      if (item->getItem()->getItemID() == itemID)
      {
         itemToBuy = item;
      }
   }

   // If item is found and the character has enough money
   if (itemToBuy && character.getCharacterGold() >= itemToBuy->getBuyPrice(itemToBuy->getbasePrice()))
   {
      if (itemToBuy->getStock() > 0)
      {
         itemToBuy->setStock(itemToBuy->getStock() - stockAmount);
         character.setCharacterGold(character.getCharacterGold() - itemToBuy->getBuyPrice(itemToBuy->getbasePrice()));
         backpack.addItem(itemToBuy->getItem(), stockAmount);
         std::cout << "Purchased " << itemID << " for " << itemToBuy->getBuyPrice(itemToBuy->getbasePrice()) << " gold." << std::endl;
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
   // cek ada itemnya apa ga di stock
   // cek gold karakter cukup apa ga
   // kurangin stocknnya
   // move item ke inventory
}

void Shop::sellItem(Item &item, Character &character, Inventory<Item> &backpack, int stockAmount)
{
   // kalo stocknya 0 atau minus gabisa dijual
   if (stockAmount <= 0)
   {
      std::cout << "Jumlah yang dijual harus lebih dari 0.\n";
      return;
   }

   // Periksa apa ada item nya di inventory, periksa juga item yang avail
   int totalAvailable = 0;
   for (int row = 0; row < ROWS; ++row)
   {
      for (int col = 0; col < COLS; ++col)
      {
         Item *slotItem = backpack.getItemBackpack(row, col);
         if (slotItem && slotItem->getItemID() == item.getItemID())
         {
            totalAvailable += backpack.getStackCount(row, col);
         }
      }
   }

   // Pastiin jumlah itemnya cukup di invent
   if (totalAvailable < stockAmount)
   {
      std::cout << "Item tidak cukup di inventory untuk dijual!\n";
      return;
   }

   // Cari item yang mau dijual di stok toko
   ShopItem *itemToSell = nullptr;
   for (auto &stock : stocks)
   {
      if (stock->getItem()->getItemID() == item.getItemID())
      {
         itemToSell = stock;
         break;
      }
   }

   // Kalau ga nemu, buat ShopItem baru
   if (!itemToSell)
   {
      int basePrice; // dapet baseprice dari item (gatau gimana kalo itemnya gapunya basePrice)
      itemToSell = new ShopItem(basePrice, 0, &item);
      stocks.push_back(itemToSell);
   }

   // Hapus item dari inventory
   backpack.removeItem(&item, stockAmount);

   // Tambahin gold ke character
   character.setCharacterGold(character.getCharacterGold() + itemToSell->getSellPrice(itemToSell->getbasePrice()));

   // Tambahin stock ke shop
   itemToSell->addStock(stockAmount);

   std::cout << "Sold " << item.getItemID() << " for "
             << itemToSell->getSellPrice(itemToSell->getbasePrice()) << " gold.\n";
}

std::vector<ShopItem *> &Shop::getShopItem()
{
   return stocks;
}

// // #<Item Name> <Item Rarity> <Base Price> <Stock>
// // Excalibur S 5000 1
// // Dragon_Armor A 3000 2
// // Mana_Potion C 500 10
// // Phoenix_Pendant B 2000 3
// // Healing_Potion D 300 15
// // Iron_Sword E 150 5