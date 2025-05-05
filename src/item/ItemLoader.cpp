// #include "../../include/item/ItemLoader.hpp"
// std::vector<Item *> loadItemsFromFile(const std::string &filename)
// {
//    std::ifstream file(filename);
//    std::vector<Item *> items;

//    if (!file)
//    {
//       throw std::runtime_error("Failed to open item file: " + filename);
//    }

//    std::string line;
//    while (getline(file, line))
//    {
//       if (line.empty())
//          continue;

//       std::istringstream iss(line);
//       std::string itemID, itemName, itemType, rarity, effect1, effect2, effect3;
//       double baseStat;

//       iss >> itemID >> itemName >> itemType >> rarity >> baseStat >> effect1 >> effect2 >> effect3;

//       ItemLoader load;
//       std::vector<Effect *> effects;
//       for (const auto &effectName : {effect1, effect2, effect3})
//       {
//          if (effectName != "-")
//          {
//             effects.push_back(load.createEffectByName(effectName));
//          }
//       }

//       // Asumsikan semua item subclass sudah diinclude
//       Item *item = nullptr;

//       if (itemType == "Weapon")
//       {
//          item = new Weapon(itemID, itemName, rarity, baseStat, effects);
//       }
//       else if (itemType == "Armor")
//       {
//          item = new Armor(itemID, itemName, rarity, baseStat, effects);
//       }
//       else if (itemType == "Potion")
//       {
//          item = new Potion(itemID, itemName, rarity, baseStat, effects); // consumable = true
//       }
//       else if (itemType == "Pendant")
//       {
//          item = new Pendant(itemID, itemName, rarity, baseStat, effects);
//       }
//       else
//       {
//          throw std::runtime_error("Unknown item type: " + itemType);
//       }

//       items.push_back(item);
//    }

//    return items;
// }