#include "io/FileLoader.hpp"
#include "item/Weapon.hpp"
#include "item/Armor.hpp"
#include "item/Potion.hpp"
#include "item/Pendant.hpp"
#include "effect/Effect.hpp"
#include "shop/ShopItem.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <memory>

using namespace std;

vector<Effect *> convertToEffects(const vector<string> &names)
{
    vector<Effect *> result;
    for (const auto &name : names)
    {
        if (name == "healByStrength")
            result.push_back(new healByStrength());
        else if (name == "magicDamagebyIntelligence")
            result.push_back(new magicDamagebyIntelligence());
        else if (name == "lifeStealbyIntelligence")
            result.push_back(new lifeStealbyIntelligence());
        else if (name == "increaseMultiplier")
            result.push_back(new increaseMultiplier());
        else if (name == "acidicCorosion")
            result.push_back(new acidicCorosion());
        else if (name == "sneakyStab")
            result.push_back(new sneakyStab());
        else if (name == "boneShard")
            result.push_back(new boneShard());
        else if (name == "brutalStrike")
            result.push_back(new brutalStrike());
        else if (name == "pulverize")
            result.push_back(new pulverize());
        else if (name == "soulSiphon")
            result.push_back(new soulSiphon());
        else if (name == "infernalCurse")
            result.push_back(new infernalCurse());
        else if (name == "witheringTouch")
            result.push_back(new witheringTouch());
        else if (name == "detoxification")
            result.push_back(new detoxification());
        else if (name == "dragonsFear")
            result.push_back(new dragonsFear());
        else if (name == "manaShield")
            result.push_back(new manaShield());
        else if (name == "frostBurn")
            result.push_back(new frostBurn());
        else if (name == "eternalLife")
            result.push_back(new eternalLife());
        else if (name == "tearsOfTheMoon")
            result.push_back(new tearsOfTheMoon());
        else if (name == "sebastiansLuckyTooth")
            result.push_back(new sebastiansLuckyTooth());
    }
    return result;
}

Item *parseItemFromLine(const string &line)
{
    istringstream iss(line);
    string id, name, type, rarity;
    double baseStat;

    if (!(iss >> id >> name >> type >> rarity >> baseStat))
    {
        throw runtime_error("file structure is invalid");
    }

    // ✅ HANYA SEKALI
    vector<string> effectNames;
    string token;
    while (iss >> token)
    {
        effectNames.push_back(token);
    }

    auto effects = convertToEffects(effectNames);

    if (type == "Weapon")
        return new Weapon(id, name, rarity, baseStat, effects);
    if (type == "Armor")
        return new Armor(id, name, rarity, baseStat, effects);
    if (type == "Potion")
        return new Potion(id, name, rarity, baseStat, effects);
    if (type == "Pendant")
        return new Pendant(id, name, rarity, baseStat, effects);

    throw runtime_error("Unknown item type: " + type);
}

void FileLoader::loadItemMaster(const string &filePath, vector<Item *> &itemMasterList)
{
    ifstream file(filePath);
    if (!file.is_open())
        throw runtime_error("Gagal membuka item.txt.");

    // Bebaskan memori sebelumnya
    for (Item *item : itemMasterList)
    {
        delete item;
    }
    itemMasterList.clear();

    string line;
    while (getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;
        try
        {
            itemMasterList.push_back(parseItemFromLine(line));
        }
        catch (const exception &e)
        {
            cerr << "[ERROR] Parsing item gagal: " << e.what() << " pada baris: " << line << endl;
        }
    }
}

void FileLoader::saveItemMaster(const string &filePath, const vector<Item *> &itemMasterList)
{
    ofstream file(filePath);
    if (!file.is_open())
        throw runtime_error("Gagal menyimpan item.txt");

    file << "#<Item ID> <Item Name> <Item Type> <Rarity> <Base Stat> <Effects>\n";
    for (const auto &item : itemMasterList)
    {
        file << item->getItemID() << " " << item->getItemName() << " "
             << item->getType() << " " << item->getRarity() << " " << item->getBaseStat();
        for (auto *effect : item->getEffects())
        {
            file << " " << effect->getName();
        }
        file << "\n";
    }
}

void FileLoader::loadInventory(const string &filePath, Inventory<Item> &inventory, const vector<Item *> &itemMasterList)
{
    ifstream file(filePath);
    if (!file.is_open())
        throw runtime_error("Gagal membuka backpack.txt");

    string line;
    while (getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        istringstream iss(line);
        int row, col, qty;
        string itemId;
        if (iss >> row >> col >> itemId >> qty)
        {
            string type;
            for (auto item : itemMasterList)
            {
                if (item->getItemID() == itemId)
                {
                    type = item->getType();
                    break;
                }
            }

            Item *foundItem = nullptr;
            for (auto *itm : itemMasterList)
            {
                if (itm->getItemID() == itemId)
                {
                    foundItem = itm;
                    break;
                }
            }

            if (foundItem)
            {
                Item *item = nullptr;
                string type = foundItem->getType();

                if (type == "Weapon")
                    item = new Weapon(itemId, foundItem->getItemName(), foundItem->getRarity(), foundItem->getBaseStat(), {});
                else if (type == "Armor")
                    item = new Armor(itemId, foundItem->getItemName(), foundItem->getRarity(), foundItem->getBaseStat(), {});
                else if (type == "Potion")
                    item = new Potion(itemId, foundItem->getItemName(), foundItem->getRarity(), foundItem->getBaseStat(), {});
                else if (type == "Pendant")
                    item = new Pendant(itemId, foundItem->getItemName(), foundItem->getRarity(), foundItem->getBaseStat(), {});

                if (item)
                    inventory.addItem(item, qty);
            }
        }
    }
}

void FileLoader::saveInventory(const string &filePath, const Inventory<Item> &inventory)
{
    ofstream file(filePath);
    if (!file.is_open())
        throw runtime_error("Gagal menyimpan backpack.txt");

    file << "#<ROW INDEX> <COL INDEX> <ITEM ID> <TOTAL STACK>\n";
    for (int i = 0; i < ROWS; ++i)
    {
        for (int j = 0; j < COLS; ++j)
        {
            auto item = inventory.getItemBackpack(i, j);
            if (item)
            {
                file << i << " " << j << " " << item->getItemID() << " " << inventory.getStackCount(i, j) << "\n";
            }
        }
    }
}
void FileLoader::loadEquipment(const string &filePath, Equipment &equipment, const vector<Item *> &itemMasterList, Unit &unit)
{
    ifstream file(filePath);
    if (!file.is_open())
        throw runtime_error("Gagal membuka equipment.txt");

    string line;
    while (getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        istringstream iss(line);
        string slot, itemId;
        if (iss >> slot >> itemId && itemId != "-")
        {
            string type;
            for (auto item : itemMasterList)
            {
                if (item->getItemID() == itemId)
                {
                    type = item->getType();
                    break;
                }
            }

            Item *foundItem = nullptr;
            for (auto *itm : itemMasterList)
            {
                if (itm->getItemID() == itemId)
                {
                    foundItem = itm;
                    break;
                }
            }

            if (foundItem)
            {
                Item *item = nullptr;
                string type = foundItem->getType();

                if (type == "Weapon")
                    item = new Weapon(itemId, foundItem->getItemName(), foundItem->getRarity(), foundItem->getBaseStat(), {});
                else if (type == "Armor")
                    item = new Armor(itemId, foundItem->getItemName(), foundItem->getRarity(), foundItem->getBaseStat(), {});
                else if (type == "Potion")
                    item = new Potion(itemId, foundItem->getItemName(), foundItem->getRarity(), foundItem->getBaseStat(), {});
                else if (type == "Pendant")
                    item = new Pendant(itemId, foundItem->getItemName(), foundItem->getRarity(), foundItem->getBaseStat(), {});

                if (item)
                    equipment.equipItem(slot, item, unit);
            }
        }
    }
}

void FileLoader::saveEquipment(const string &filePath, const Equipment &equipment)
{
    ofstream file(filePath);
    if (!file.is_open())
        throw runtime_error("Gagal menyimpan equipment.txt");

    file << "#<SLOT> <ITEM ID>\n";
    string slots[] = {"WEAPON", "ARMOR_HEAD", "ARMOR_BODY", "ARMOR_FOOT", "PENDANT"};
    for (const auto &slot : slots)
    {
        Item *item = equipment.getItem(slot);
        file << slot << " " << (item ? item->getItemID() : "-") << "\n";
    }
}

void FileLoader::loadShop(const string &filePath, Shop &shop, const vector<Item *> &itemMasterList)
{
    ifstream file(filePath);
    if (!file.is_open())
        throw runtime_error("Gagal membuka shop.txt");

    for (auto item : shop.getShopItem())
    {
        delete item;
    }
    shop.restock();

    string line;
    while (getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        istringstream iss(line);
        string name, rarity;
        double price;
        int stock;
        if (iss >> name >> rarity >> price >> stock)
        {
            string type;
            for (auto item : itemMasterList)
            {
                if (item->getItemName() == name)
                {
                    type = item->getType();
                    break;
                }
            }

            Item *itemPtr = nullptr;
            if (type == "Weapon")
            {
                itemPtr = new Weapon(name.substr(0, 3), name, rarity, 10.0, vector<Effect *>());
            }
            else if (type == "Armor")
            {
                itemPtr = new Armor(name.substr(0, 3), name, rarity, 10.0, vector<Effect *>());
            }
            else if (type == "Potion")
            {
                itemPtr = new Potion(name.substr(0, 3), name, rarity, 10.0, vector<Effect *>());
            }
            else if (type == "Pendant")
            {
                itemPtr = new Pendant(name.substr(0, 3), name, rarity, 10.0, vector<Effect *>());
            }

            if (itemPtr)
            {
                ShopItem *shopItem = new ShopItem(price, stock, itemPtr);
                shop.addStock(shopItem, stock);
            }
        }
    }
}

void FileLoader::saveShop(const string &filePath, const Shop &shop)
{
    ofstream file(filePath);
    if (!file.is_open())
        throw runtime_error("Gagal menyimpan shop.txt");

    file << "#<Item Name> <Item Rarity> <Base Price> <Stock>\n";

    auto &shopItems = const_cast<Shop &>(shop).getShopItem();

    for (auto *item : shopItems)
    {
        if (item && item->getItem())
        {
            Item *itemCopy = item->getItem();
            double basePrice = item->getbasePrice();
            int stock = item->getStock();

            file << itemCopy->getItemName() << " "
                 << itemCopy->getRarity() << " "
                 << basePrice << " "
                 << stock << "\n";
        }
    }
}

void FileLoader::loadMobLoot(const string &filePath, vector<tuple<string, string, double>> &mobLootTable)
{
    ifstream file(filePath);
    if (!file.is_open())
        throw runtime_error("Gagal membuka mobloot.txt");

    mobLootTable.clear();
    string line;
    while (getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;
        istringstream iss(line);
        string mob, itemId;
        double prob;
        if (!(iss >> mob >> itemId >> prob))
            throw runtime_error("file structure is invalid");
        mobLootTable.emplace_back(mob, itemId, prob);
    }
}

void FileLoader::saveMobLoot(const string &filePath, const vector<tuple<string, string, double>> &mobLootTable)
{
    ofstream file(filePath);
    if (!file.is_open())
        throw runtime_error("Gagal menyimpan mobloot.txt");

    file << "#<Mob> <ITEM ID> <PROBABILITY>\n";
    for (const auto &[mob, id, prob] : mobLootTable)
    {
        file << mob << " " << id << " " << prob << "\n";
    }
}
