// #include "../../include/shop/Shop.hpp"
// #include "../../include/shop/ShopItem.hpp"
// #include "../../include/item/Armor.hpp"
// #include "../../include/item/Weapon.hpp"
// #include "../../include/item/Pendant.hpp"
// #include "../../include/item/Potion.hpp"

// Shop::Shop()
// {
//    restock();
//    std::cout << "Shop restocked." << std::endl;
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
//       shopItem->getItem();
//       std::cout << "Harga: " << shopItem->getBuyPrice(shopItem->getbasePrice())
//                 << " | Stok: " << shopItem->getStock() << std::endl;
//    }
//    std::cout << "===================" << std::endl;
// }

// void Shop::addStock(ShopItem *shopItem, int addedStock)
// {
//    bool found = false;
//    for (auto &existingItem : stocks)
//    {
//       if (existingItem->getItem()->getItemID() == shopItem->getItem()->getItemID())
//       {
//          existingItem->addStock(addedStock);
//          found = true;
//          return;
//       }
//    }
//    if (!found)
//    {
//       shopItem->setStock(addedStock);
//       stocks.push_back(std::move(shopItem));
//    }
// }

// void Shop::buyItem(std::string itemID, Character &character, Inventory<Item> &backpack, int stockAmount)
// {
//    // Search for the item in the stock
//    ShopItem *itemToBuy = nullptr;
//    for (auto &item : stocks)
//    {
//       if (item->getItem()->getItemID() == itemID)
//       {
//          itemToBuy = item;
//          return;
//       }
//    }

//    // If item is found and the character has enough money
//    if (itemToBuy && character.getCharacterGold() >= itemToBuy->getBuyPrice(itemToBuy->getbasePrice()))
//    {
//       if (itemToBuy->getStock() > 0)
//       {
//          // Remove item from stock and deduct the character's money
//          itemToBuy->setStock(itemToBuy->getStock() - stockAmount);
//          character.setCharacterGold(character.getCharacterGold() - itemToBuy->getBuyPrice(itemToBuy->getbasePrice()));

//          // Add item to the character's backpack
//          backpack.addItem(itemToBuy->getItem(), 0, 1, stockAmount); // Pass the Item pointer from the ShopItem

//          std::cout << "Purchased " << itemID << " for " << itemToBuy->getBuyPrice(itemToBuy->getbasePrice()) << " gold." << std::endl;
//       }
//       else
//       {
//          std::cout << "Sorry, " << itemID << " is out of stock." << std::endl;
//       }
//    }
//    else
//    {
//       std::cout << "Not enough gold or item not available in stock!" << std::endl;
//    }
//    // cek ada itemnya apa ga di stock
//    // cek gold karakter cukup apa ga
//    // kurangin stocknnya
//    // move item ke inventory
// }

// void Shop::sellItem(std::string itemID, Character &character, Inventory<Item> &backpack, int stockAmount)
// {
//    // unequip item dari mereka atau ambil dari inventory
//    Item * itemToSell->unuseItem(character); // assume method exists
//    if (itemToSell)
//    {
//       double price = 0;
//       for (auto &shopItem : stocks)
//       {
//          if (shopItem->getItem()->getItemID() == itemID)
//          {
//             price = shopItem->getSellPrice(shopItem->getBasePrice());
//             shopItem->setStock(shopItem->getStock() + 1);
//             break;
//          }
//       }
//       if (price == 0)
//          price = itemToSell->getBaseStat(); // fallback price
//       character.addCharacterGold(price);
//       return itemToSell;
//    }
//    std::cout << "Item not in inventory." << std::endl;
//    return nullptr;
// }

// std::vector<ShopItem *> &Shop::getShopItem()
// {
//    return stocks;
// }

// // // #<Item Name> <Item Rarity> <Base Price> <Stock>
// // // Excalibur S 5000 1
// // // Dragon_Armor A 3000 2
// // // Mana_Potion C 500 10
// // // Phoenix_Pendant B 2000 3
// // // Healing_Potion D 300 15
// // // Iron_Sword E 150 5
