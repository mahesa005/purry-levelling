#include "../../include/shop/Shop.hpp"

Shop::Shop(){

}

// #<Item Name> <Item Rarity> <Base Price> <Stock>
// Excalibur S 5000 1
// Dragon_Armor A 3000 2
// Mana_Potion C 500 10
// Phoenix_Pendant B 2000 3
// Healing_Potion D 300 15
// Iron_Sword E 150 5

// for (auto& pair : stock) {
//    pair.second = Collection<Item>();
//    std::random_device rd;
//    std::mt19937 gen(rd());
//    std::uniform_int_distribution<> levelDis(1, 10);
//    std::uniform_int_distribution<> statDis(10, 100);

//    if (pair.first == ItemType::Armor) {
//        std::vector<ArmorType> armorTypes = {ArmorType::Head, ArmorType::Body, ArmorType::Leg, ArmorType::Arm};
//        for (int i = 0; i < 5; ++i) {
//            Rarity rarity = getRandomRarity();
//            int level = levelDis(gen);
//            double baseStat = statDis(gen);
//            ArmorType armorType = armorTypes[i % armorTypes.size()];
//            std::string name = std::string(toString(armorType)) + "_" + std::string(toString(rarity)) + "_" + std::to_string(i);
//            pair.second.add(Item::createItem(generateItemID(), name, pair.first, armorType, rarity, level, baseStat));
//        }
//    } else {
//        for (int i = 0; i < 5; ++i) {
//            Rarity rarity = getRandomRarity();
//            int level = levelDis(gen);
//            double baseStat = statDis(gen);
//            std::string name = std::string(toString(pair.first)) + "_" + std::string(toString(rarity)) + "_" + std::to_string(i);
//            pair.second.add(Item::createItem(generateItemID(), name, pair.first, ArmorType::Body, rarity, level, baseStat));
//        }
//    }
// }

// std::unique_ptr<Item> Shop::buyItem(std::string_view itemID, double& playerGold) {
//    for (auto& pair : stock) {
//        if (auto* item = pair.second.find(itemID)) {
//            if (playerGold >= item->getBuyPrice()) {
//                playerGold -= item->getBuyPrice();
//                ArmorType armorType = ArmorType::Body; // Default untuk non-armor
//                if (auto* armor = dynamic_cast<Armor*>(item)) {
//                    armorType = armor->getArmorType();
//                }
//                auto boughtItem = Item::createItem(item->getItemID(), item->getName(), item->getType(),
//                                                  armorType, item->getRarity(), item->getLevel(), item->getScaledStat());
//                pair.second.remove(itemID);
//                return boughtItem;
//            }
//            throw std::runtime_error("Gold tidak cukup!");
//        }
//    }
//    throw std::runtime_error("Item tidak ditemukan!");
// }

// void Shop::sellItem(std::unique_ptr<Item> item, double& playerGold) {
//    playerGold += item->getSellPrice();
// }