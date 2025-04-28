#include "../../include/shop/Shop.hpp"

template <typename T>
Shop<T>::Shop()
    : basePrice(0.0), stockAmount(0)
{
   // Inisialisasi apapun yang perlu di sini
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
void Shop<T>::restock()
{
   std::cout << "Restocking items..." << std::endl;
   // Implementasi restock bisa load dari file / generate item baru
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
   double price = item->getBuyPrice();
   if (playerGold < price)
   {
      std::cout << "Not enough gold!\n";
      return nullptr;
   }

   playerGold -= price;
   it->second.pop_back();

   std::cout << "Bought item: " << item->getName() << " for " << price << " gold.\n";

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

   double sellPrice = item->getSellPrice();
   playerGold += sellPrice;

   stock[item->getName()].push_back(item.release());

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

// // for (auto& pair : stock) {
// //    pair.second = Collection<Item>();
// //    std::random_device rd;
// //    std::mt19937 gen(rd());
// //    std::uniform_int_distribution<> levelDis(1, 10);
// //    std::uniform_int_distribution<> statDis(10, 100);

// //    if (pair.first == ItemType::Armor) {
// //        std::vector<ArmorType> armorTypes = {ArmorType::Head, ArmorType::Body, ArmorType::Leg, ArmorType::Arm};
// //        for (int i = 0; i < 5; ++i) {
// //            Rarity rarity = getRandomRarity();
// //            int level = levelDis(gen);
// //            double baseStat = statDis(gen);
// //            ArmorType armorType = armorTypes[i % armorTypes.size()];
// //            std::string name = std::string(toString(armorType)) + "_" + std::string(toString(rarity)) + "_" + std::to_string(i);
// //            pair.second.add(Item::createItem(generateItemID(), name, pair.first, armorType, rarity, level, baseStat));
// //        }
// //    } else {
// //        for (int i = 0; i < 5; ++i) {
// //            Rarity rarity = getRandomRarity();
// //            int level = levelDis(gen);
// //            double baseStat = statDis(gen);
// //            std::string name = std::string(toString(pair.first)) + "_" + std::string(toString(rarity)) + "_" + std::to_string(i);
// //            pair.second.add(Item::createItem(generateItemID(), name, pair.first, ArmorType::Body, rarity, level, baseStat));
// //        }
// //    }
// // }

// // std::unique_ptr<Item> Shop::buyItem(std::string_view itemID, double& playerGold) {
// //    for (auto& pair : stock) {
// //        if (auto* item = pair.second.find(itemID)) {
// //            if (playerGold >= item->getBuyPrice()) {
// //                playerGold -= item->getBuyPrice();
// //                ArmorType armorType = ArmorType::Body; // Default untuk non-armor
// //                if (auto* armor = dynamic_cast<Armor*>(item)) {
// //                    armorType = armor->getArmorType();
// //                }
// //                auto boughtItem = Item::createItem(item->getItemID(), item->getName(), item->getType(),
// //                                                  armorType, item->getRarity(), item->getLevel(), item->getScaledStat());
// //                pair.second.remove(itemID);
// //                return boughtItem;
// //            }
// //            throw std::runtime_error("Gold tidak cukup!");
// //        }
// //    }
// //    throw std::runtime_error("Item tidak ditemukan!");
// // }

// // void Shop::sellItem(std::unique_ptr<Item> item, double& playerGold) {
// //    playerGold += item->getSellPrice();
// // }