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
   std::string selectedType;
   std::cout << "\n=== Pilih Tipe Item yang Ingin Dilihat ===" << std::endl;
   std::cout << "1. Weapon\n" ;std::cout << "2. Armor\n" ;std::cout << "3. Pendant\n" ;std::cout << "4. Potion\n" ;std::cout << "Masukkan pilihan: ";
   int pilihan;
   std::cin >> pilihan;

   switch (pilihan)
   {
   case 1:
      selectedType = "Weapon";
      break;
   case 2:
      selectedType = "Armor";
      break;
   case 3:
      selectedType = "Pendant";
      break;
   case 4:
      selectedType = "Consumable";
      break;
   default:
      std::cout << "Pilihan tidak valid." << std::endl;
      return;
   }

   std::cout << "\n=== Daftar Item Tipe: " << selectedType << " ===" << std::endl;
   bool found = false;
   for (const auto &shopItem : stocks)
   {
      if (shopItem->getItem()->getType() == selectedType)
      {
         found = true;
         std::cout
             << "ID: " << shopItem->getItem()->getItemID()
             << " | Nama: " << shopItem->getItem()->getItemName()
             << " | Harga: " << shopItem->getBuyPrice(shopItem->getbasePrice())
             << " | Stok: " << shopItem->getStock()
             << std::endl;
      }
   }

   if (!found)
   {
      std::cout << "Tidak ada item dengan tipe tersebut di toko." << std::endl;
   }

   std::cout << "==============================" << std::endl;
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
   if (!itemToBuy)
   {
      std::cout << "Item tidak ditemukan di stok!\n";
      return;
   }

   int totalPrice = itemToBuy->getBuyPrice(itemToBuy->getbasePrice()) * stockAmount;

   if (itemToBuy->getStock() < stockAmount)
   {
      std::cout << itemID << "is out of stock, Stock avail: " << itemToBuy->getStock() << "\n";
      return;
   }

   if (character.getCharacterGold() < totalPrice)
   {
      std::cout << "Not enough gold or item not available in stock! need " << totalPrice << " gold.\n";
      return;
   }

   // Eksekusi pembelian
   itemToBuy->setStock(itemToBuy->getStock() - stockAmount);
   character.setCharacterGold(character.getCharacterGold() - totalPrice);
   backpack.addItem(itemToBuy->getItem(), stockAmount);

   std::cout << "Purchased" << stockAmount << " " << itemID << " for " << totalPrice << " gold.\n";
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