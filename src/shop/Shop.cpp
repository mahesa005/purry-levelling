// #include "../../include/shop/Shop.hpp"
// #include "../../include/item/Armor.hpp"
// #include "../../include/item/Weapon.hpp"
// #include "../../include/item/Pendant.hpp"
// #include "../../include/item/Potion.hpp"

// Shop::Shop()
// {
// }

// void Shop::restock()
// {
//    // buat penggabungan
// }

// void Shop::displayStock()
// {
//    // std::cout << "===== Shop Stock =====\n";
//    // for (const auto &[itemID, entry] : stock)
//    // {
//    //    std::cout << "Item ID: " << itemID << "\n";
//    //    entry.item->display(); // asumsi item punya method display()
//    //    std::cout << "Base Price: " << entry.basePrice << "\n";
//    //    std::cout << "Buy Price: " << entry.item->getBuyPrice(entry.basePrice) << "\n";
//    //    std::cout << "Stock: " << entry.stockAmount << "\n\n";
//    // }
// }

// void Shop::addStock()
// {
// }

// std::unique_ptr<Item> Shop::buyItem(std::string_view itemID, Character &character)
// {
// }

// void Shop::sellItem(std::unique_ptr<Item> item, Character &character)
// {
//    //    if (!item)
//    //    {
//    //       std::cout << "Item kosong!\n";
//    //       return;
//    //    }

//    //    double sellPrice = item->getSellPrice(basePrice);
//    //    character.addCharacterGold(sellPrice);
//    //    std::cout << "Item sold for " << sellPrice << " gold.\n";
//    //    std::string itemID = item->getItemID();
//    //    if (stock.count(itemID))
//    //    {
//    //       stock[itemID].stockAmount++;
//    //    }
// }

// // // // #<Item Name> <Item Rarity> <Base Price> <Stock>
// // // // Excalibur S 5000 1
// // // // Dragon_Armor A 3000 2
// // // // Mana_Potion C 500 10
// // // // Phoenix_Pendant B 2000 3
// // // // Healing_Potion D 300 15
// // // // Iron_Sword E 150 5
