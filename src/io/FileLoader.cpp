// #include "io/FileLoader.hpp"
// #include "item/Weapon.hpp"
// #include "item/Armor.hpp"
// #include "item/Potion.hpp"
// #include "item/Pendant.hpp"
// #include "inventory/Inventory.hpp"
// #include "inventory/Equipment.hpp"
// #include "shop/Shop.hpp"
// #include "effect/Effect.hpp"

// #include <fstream>
// #include <sstream>
// #include <stdexcept>
// #include <iostream>

// using namespace std;

// vector<Effect *> convertToEffects(const vector<string> &names)
// {
//    vector<Effect *> result;
//    for (const string &name : names)
//    {
//       if (name == "healByStrength")
//          result.push_back(new healByStrength());
//       else if (name == "magicDamagebyIntelligence")
//          result.push_back(new magicDamagebyIntelligence());
//       else if (name == "lifeStealbyIntelligence")
//          result.push_back(new lifeStealbyIntelligence());
//       else if (name == "increaseMultiplier")
//          result.push_back(new increaseMultiplier());
//       else if (name == "acidicCorosion")
//          result.push_back(new acidicCorosion());
//       else if (name == "sneakyStab")
//          result.push_back(new sneakyStab());
//       else if (name == "boneShard")
//          result.push_back(new boneShard());
//       else if (name == "brutalStrike")
//          result.push_back(new brutalStrike());
//       else if (name == "pulverize")
//          result.push_back(new pulverize());
//       else if (name == "soulSiphon")
//          result.push_back(new soulSiphon());
//       else if (name == "infernalCurse")
//          result.push_back(new infernalCurse());
//       else if (name == "witheringTouch")
//          result.push_back(new witheringTouch());
//    }
//    return result;
// }

// shared_ptr<Item> parseItemFromLine(const string &line)
// {
//    istringstream iss(line);
//    string id, name, type, rarity;
//    double baseStat;
//    if (!(iss >> id >> name >> type >> rarity >> baseStat))
//    {
//       throw runtime_error("file structure is invalid");
//    }

//    vector<string> effectNames;
//    string token;
//    while (iss >> token)
//    {
//       effectNames.push_back(token);
//    }

//    vector<Effect *> effects = convertToEffects(effectNames);

//    if (type == "Weapon")
//       return Weapon item(id, name, rarity, baseStat, effects);
//    if (type == "Armor")
//       return make_shared<Armor>(id, name, rarity, baseStat, effects);
//    if (type == "Potion")
//       return make_shared<Potion>(id, name, rarity, baseStat, effects);
//    if (type == "Pendant")
//       return make_shared<Pendant>(id, name, rarity, baseStat, effects);

//    throw runtime_error("Unknown item type: " + type);
// }

// void FileLoader::loadItemMaster(const string &filePath, vector<shared_ptr<Item>> &itemMasterList)
// {
//    ifstream file(filePath);
//    if (!file.is_open())
//    {
//       throw runtime_error("Gagal membuka item.txt. Pastikan file item.txt ada di direktori yang benar.");
//    }

//    itemMasterList.clear();
//    string line;
//    while (getline(file, line))
//    {
//       if (line.empty() || line[0] == '#')
//          continue;

//       try
//       {
//          itemMasterList.push_back(parseItemFromLine(line));
//       }
//       catch (const runtime_error &e)
//       {
//          cerr << "[ERROR] Parsing item gagal: " << e.what() << " pada baris: " << line << endl;
//          continue;
//       }
//    }
// }

// void FileLoader::saveItemMaster(const string &filePath, const vector<shared_ptr<Item>> &itemMasterList)
// {
//    ofstream file(filePath);
//    if (!file.is_open())
//       throw runtime_error("Gagal menyimpan item.txt");

//    file << "#<Item ID> <Item Name> <Item Type> <Rarity> <Base Stat> <Effects>\n";
//    for (const auto &item : itemMasterList)
//    {
//       file << item->getItemID() << " "
//            << item->getItemName() << " "
//            << item->getType() << " "
//            << item->getRarity() << " "
//            << item->getBaseStat();
//       for (const auto &eff : item->getEffects())
//       {
//          file << " " << eff->getName();
//       }
//       file << "\n";
//    }
// }

// // void FileLoader::loadInventory(const string &filePath, Inventory<Item> &inventory)
// // {
// //    ifstream file(filePath);
// //    if (!file.is_open())
// //       throw runtime_error("Gagal membuka backpack.txt");

// //    string line;
// //    while (getline(file, line))
// //    {
// //       if (line.empty() || line[0] == '#')
// //          continue;
// //       istringstream iss(line);
// //       int row, col, qty;
// //       string itemId;
// //       if (iss >> row >> col >> itemId >> qty)
// //       {
// //          inventory.setItemAt(row, col, itemId, qty);
// //       }
// //    }
// // }

// // void FileLoader::saveInventory(const string &filePath, const Inventory &inventory)
// // {
// //    ofstream file(filePath);
// //    if (!file.is_open())
// //       throw runtime_error("Gagal menyimpan backpack.txt");

// //    file << "#<ROW INDEX> <COL INDEX> <ITEM ID> <TOTAL STACK>\n";
// //    for (int i = 0; i < Inventory::getRowCount(); ++i)
// //    {
// //       for (int j = 0; j < Inventory::getColCount(); ++j)
// //       {
// //          string id = inventory.getItemIDAt(i, j);
// //          int qty = inventory.getTotalStackAt(i, j);
// //          if (!id.empty())
// //          {
// //             file << i << " " << j << " " << id << " " << qty << "\n";
// //          }
// //       }
// //    }
// // }

// // void FileLoader::loadEquipment(const string &filePath, Equipment &equipment)
// // {
// //    ifstream file(filePath);
// //    if (!file.is_open())
// //       throw runtime_error("Gagal membuka equipment.txt");

// //    string slot, itemId;
// //    while (file >> slot >> itemId)
// //    {
// //       if (slot.empty())
// //          throw runtime_error("file structure is invalid");
// //       if (itemId != "-")
// //       {
// //          equipment.setSlot(slot, Inventory::createItemFromID(itemId));
// //       }
// //    }
// // }

// // void FileLoader::saveEquipment(const string &filePath, const Equipment &equipment)
// // {
// //    ofstream file(filePath);
// //    if (!file.is_open())
// //       throw runtime_error("Gagal menyimpan equipment.txt");

// //    vector<string> slots = {"Weapon", "Armor_Head", "Armor_Body", "Armor_Foot", "Pendant"};
// //    for (const auto &slot : slots)
// //    {
// //       file << slot << " " << equipment.getEquippedItemID(slot) << "\n";
// //    }
// // }

// // void FileLoader::loadShop(const string &filePath, Shop<Item> &shop)
// // {
// //    ifstream file(filePath);
// //    if (!file.is_open())
// //    {
// //       throw runtime_error("Gagal membuka shop.txt. Pastikan file shop.txt ada di direktori yang benar.");
// //    }

// //    string line;
// //    while (getline(file, line))
// //    {
// //       if (line.empty() || line[0] == '#')
// //          continue;

// //       istringstream iss(line);
// //       string name, rarity;
// //       double baseStat;
// //       int qty;

// //       if (!(iss >> name >> rarity >> baseStat >> qty))
// //       {
// //          cerr << "[ERROR] Format baris tidak valid: " << line << endl;
// //          throw runtime_error("file structure is invalid");
// //       }

// //       for (int i = 0; i < qty; ++i)
// //       {
// //          try
// //          {
// //             Item *newItem = nullptr;
// //             if (name.find("Sword") != string::npos || name.find("Excalibur") != string::npos)
// //             {
// //                newItem = new Weapon(name.substr(0, 3), name, rarity, baseStat, {});
// //             }
// //             else if (name.find("Armor") != string::npos)
// //             {
// //                newItem = new Armor(name.substr(0, 3), name, rarity, baseStat, {});
// //             }
// //             else if (name.find("Potion") != string::npos)
// //             {
// //                newItem = new Potion(name.substr(0, 3), name, rarity, baseStat, {});
// //             }
// //             else if (name.find("Pendant") != string::npos)
// //             {
// //                newItem = new Pendant(name.substr(0, 3), name, rarity, baseStat, {});
// //             }

// //             if (newItem)
// //             {
// //                shop.addStock(name, newItem);
// //             }
// //          }
// //          catch (const exception &e)
// //          {
// //             cerr << "[ERROR] Gagal menambah stok item: " << e.what() << " pada baris: " << line << endl;
// //          }
// //       }
// //    }
// // }

// // void FileLoader::saveShop(const string &filePath, const Shop<Item> &shop)
// // {
// //    ofstream file(filePath);
// //    if (!file.is_open())
// //       throw runtime_error("Gagal menyimpan shop.txt");

// //    file << "#<Item Name> <Item Rarity> <Base Price> <Stock>\n";
// //    for (const auto &[name, qty] : shop.exportShopData())
// //    {
// //       file << name << " Common 100 " << qty << "\n";
// //    }
// // }

// // void FileLoader::loadMobLoot(const string &filePath, vector<tuple<string, string, double>> &mobLootTable)
// // {
// //    ifstream file(filePath);
// //    if (!file.is_open())
// //       throw runtime_error("Gagal membuka mobloot.txt");

// //    mobLootTable.clear();
// //    string line;
// //    while (getline(file, line))
// //    {
// //       if (line.empty() || line[0] == '#')
// //          continue;
// //       istringstream iss(line);
// //       string mob, itemId;
// //       double prob;
// //       if (!(iss >> mob >> itemId >> prob))
// //       {
// //          throw runtime_error("file structure is invalid");
// //       }
// //       mobLootTable.emplace_back(mob, itemId, prob);
// //    }
// // }

// // void FileLoader::saveMobLoot(const string &filePath, const vector<tuple<string, string, double>> &mobLootTable)
// // {
// //    ofstream file(filePath);
// //    if (!file.is_open())
// //       throw runtime_error("Gagal menyimpan mobloot.txt");

// //    file << "#<Mob> <ITEM ID> <PROBABILITY>\n";
// //    for (const auto &[mob, id, prob] : mobLootTable)
// //    {
// //       file << mob << " " << id << " " << prob << "\n";
// //    }
// // }