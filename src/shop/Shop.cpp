// #include "../../include/shop/Shop.hpp"
// #include "../../include/shop/ShopItem.hpp"
// #include "../../include/item/Armor.hpp"
// #include "../../include/item/Weapon.hpp"
// #include "../../include/item/Pendant.hpp"
// #include "../../include/item/Potion.hpp"

// Shop::Shop()
// {
//    restock();
// }

// void Shop::restock()
// {
//    stocks.clear();
//    for (auto &shopItem : stocks)
//    {
//       shopItem->setStock(shopItem->getStock());
//    }
// }

// void Shop::displayStock()
// {
//    std::cout << "\n=== Inventaris Toko ===" << std::endl;
//    if (stocks.empty())
//    {
//       std::cout << "Toko kehabisan stok!" << std::endl;
//       return;
//    }

//    for (const auto &shopItem : stocks)
//    {
//       shopItem->getItem()->displayItem();
//       std::cout << "Harga: " << shopItem->getBuyPrice(shopItem->getbasePrice())
//                 << " | Stok: " << shopItem->getStock() << std::endl;
//    }
//    std::cout << "===================" << std::endl;
// }

// void Shop::addStock(std::unique_ptr<ShopItem> shopItem, int addedStock)
// {
//    bool found = false;
//    for (auto &existingItem : stocks)
//    {
//       if (*existingItem == shopItem)
//       {
//          existingItem->addStock(addedStock);
//          found = true;
//          break;
//       }
//    }
//    if (!found)
//    {
//       shopItem->setStock(addedStock);
//       stocks.push_back(std::move(shopItem));
//    }
// }

// std::unique_ptr<Item> Shop::buyItem(std::string itemID, Character &character)
// {

//    for (auto it = stocks.begin(); it != stocks.end(); ++it)
//    {
//       if ((*it)->getItem()->getItemID() == itemID)
//       {
//          if ((*it)->getStock() <= 0)
//          {
//             std::cout << "Item " << itemID << " kehabisan stok!" << std::endl;
//             return nullptr;
//          }
//          double buyPrice = (*it)->getBuyPrice((*it)->getbasePrice());
//          if (character.getCharacterGold() < buyPrice)
//          {
//             std::cout << "Uang tidak cukup untuk membeli " << itemID << "!" << std::endl;
//             return nullptr;
//          }

//          // Process purchase
//          character.removeCharacterGold(buyPrice);
//          (*it)->removeStock(1);
//          auto item = (*it)->getItem()->clone();

//          size_t row;
//          size_t col;

//          // Add to character's inventory
//          character.getInventory()->addItem(std::move(item), row, col);

//          // Remove item from stock if stock is depleted
//          if ((*it)->getStock() == 0)
//          {
//             stocks.erase(it);
//          }

//          std::cout << character.getName() << " membeli " << itemID << " seharga "
//                    << buyPrice << " mata uang." << std::endl;
//          return nullptr; // Item already added to inventory
//       }
//    }
//    std::cout << "Item " << itemID << " tidak ditemukan di toko!" << std::endl;
//    return nullptr;
//    // cek ada itemnya apa ga di stock
//    // cek gold karakter cukup apa ga
//    // kurangin stocknnya
//    // move item ke inventory
// }

// void Shop::sellItem(std::string itemID, Character &character)
// {
//    // Remove item from character's inventory
//    std::unique_ptr<Item> item;
//    try
//    {
//       // Assuming inventory is 4x8, search for the item
//       for (size_t row = 0; row < 4; ++row)
//       {
//          for (size_t col = 0; col < 8; ++col)
//          {
//             auto &slot = character.getInventory()->grid[row][col];
//             if (slot.first && slot.first->getItemID() == itemID)
//             {
//                character.getInventory()->removeItem(row, col, 1);
//                break;
//             }
//          }
//          if (item)
//             break;
//       }
//    }
//    catch (const std::exception &e)
//    {
//       std::cout << "Error removing item: " << e.what() << std::endl;
//       return;
//    }

//    if (!item)
//    {
//       std::cout << "Item " << itemID << " tidak ditemukan di inventaris!" << std::endl;
//       return;
//    }

//    // Calculate sell price and add gold to character
//    double basePrice = shopitem->getbasePrice(); // Default base price, adjust based on item type if needed
//    auto shopItem = std::make_unique<ShopItem>(basePrice, 1, item.get());
//    double sellPrice = shopItem->getSellPrice(basePrice);
//    character.addCharacterGold(sellPrice);

//    // Add item back to shop stock
//    addStock(std::make_unique<ShopItem>(basePrice, 1, item.release()), 1);

//    std::cout << character.getName() << " menjual " << itemID << " seharga "
//              << sellPrice << " mata uang." << std::endl;
// }

// std::vector<std::unique_ptr<ShopItem>> Shop::*getShopItem()
// {
// }

// // // #<Item Name> <Item Rarity> <Base Price> <Stock>
// // // Excalibur S 5000 1
// // // Dragon_Armor A 3000 2
// // // Mana_Potion C 500 10
// // // Phoenix_Pendant B 2000 3
// // // Healing_Potion D 300 15
// // // Iron_Sword E 150 5
