// #include "../../include/shop/Shop.hpp"
// #include <fstream>
// #include <sstream>

// template <typename T>
// Shop<T>::Shop() : stockAmount(0)
// {
//    // Inisialisasi apapun yang perlu di sini
// }

// template <typename T>
// Shop<T>::~Shop()
// {
//    // Bersihkan memory yang digunakan (kalau ada)
//    for (auto &pair : stock)
//    {
//       for (Item *item : pair.second)
//       {
//          delete item; // Karena pakai raw pointer, harus di-delete
//       }
//    }
// }

// template <typename T>
// void Shop<T>::addStock(const std::string &name, Item *item)
// {
//    stock[name].push_back(item);
// }

// template <typename T>
// void Shop<T>::restock()
// {
//    std::cout << "Restocking items..." << std::endl;
//    std::ifstream file("items.txt");
//    if (!file)
//    {
//       std::cerr << "Error: Cannot open items.txt\n";
//       return;
//    }

//    std::string line;
//    while (std::getline(file, line))
//    {
//       std::stringstream ss(line);
//       std::string name, rarity;
//       double price;
//       int amount;

//       ss >> name >> rarity >> price >> amount;

//       for (int i = 0; i < amount; ++i)
//       {
//          Item *newItem = nullptr;

//          if (name.find("Sword") != std::string::npos || name.find("Excalibur") != std::string::npos)
//          {
//             newItem = new Weapon(name.substr(0, 3), name, rarity, price, {"Damage_Boost"});
//          }
//          else if (name.find("Armor") != std::string::npos)
//          {
//             newItem = new Armor(name.substr(0, 3), name, rarity, price, {"Defense_Boost"});
//          }
//          else if (name.find("Potion") != std::string::npos)
//          {
//             newItem = new Potion(name.substr(0, 3), name, rarity, price, {"Health_Regeneration"});
//          }
//          else if (name.find("Pendant") != std::string::npos)
//          {
//             newItem = new Pendant(name.substr(0, 3), name, rarity, price, {"Magic_Enhancement"});
//          }

//          if (newItem)
//          {
//             addStock(name, newItem);
//          }
//       }
//    }
// }

// // Display stock
// template <typename T>
// void Shop<T>::displayStock()
// {
//    std::cout << "Shop Stock:\n";
//    for (const auto &pair : stock)
//    {
//       std::cout << "Item Name: " << pair.first << "\n";
//       std::cout << "Quantity: " << pair.second.size() << "\n";
//    }
// }

// // Buying item
// template <typename T>
// std::unique_ptr<Item> Shop<T>::buyItem(std::string_view itemID, double &playerGold)
// {
//    auto it = stock.find(std::string(itemID));
//    if (it == stock.end() || it->second.empty())
//    {
//       std::cout << "Item not available!\n";
//       return nullptr;
//    }

//    Item *item = it->second.back();
//    double price = item->getBuyPrice(basePrice);
//    if (playerGold < price)
//    {
//       std::cout << "Not enough gold!\n";
//       return nullptr;
//    }

//    playerGold -= price;
//    it->second.pop_back();

//    std::cout << "Bought item: " << item->getItemName() << " for " << price << " gold.\n";

//    return std::unique_ptr<Item>(item);
// }

// // Selling item
// template <typename T>
// void Shop<T>::sellItem(std::unique_ptr<Item> item, double &playerGold)
// {
//    if (!item)
//    {
//       std::cout << "Invalid item.\n";
//       return;
//    }

//    double sellPrice = item->getSellPrice(basePrice);
//    playerGold += sellPrice;

//    stock[item->getItemName()].push_back(item.release());

//    std::cout << "Sold item for " << sellPrice << " gold.\n";
// }

// // Explicit template instantiation (wajib kalau pisah .cpp & .hpp)
// template class Shop<int>;

// // Misalnya mau Shop<int>, nanti bisa ganti sesuai penggunaan
// // // #<Item Name> <Item Rarity> <Base Price> <Stock>
// // // Excalibur S 5000 1
// // // Dragon_Armor A 3000 2
// // // Mana_Potion C 500 10
// // // Phoenix_Pendant B 2000 3
// // // Healing_Potion D 300 15
// // // Iron_Sword E 150 5
