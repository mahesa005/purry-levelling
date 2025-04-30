#include "io/FileLoader.hpp"
#include "item/Weapon.hpp"
#include "item/Armor.hpp"
#include "item/Potion.hpp"
#include "item/Pendant.hpp"
#include "inventory/Inventory.hpp"
#include "inventory/Equipment.hpp"
#include "shop/Shop.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>

using namespace std;

shared_ptr<Item> parseItemFromLine(const string& line) {
    istringstream iss(line);
    string id, name, type, rarity;
    double baseStat;
    iss >> id >> name >> type >> rarity >> baseStat;

    vector<string> effects;
    string effect;
    while (iss >> effect) {
        if (effect != "-") effects.push_back(effect);
    }

    if (type == "Weapon") return make_shared<Weapon>(id, name, rarity, baseStat, effects);
    if (type == "Armor") return make_shared<Armor>(id, name, rarity, baseStat, effects);
    if (type == "Potion") return make_shared<Potion>(id, name, rarity, baseStat, effects);
    if (type == "Pendant") return make_shared<Pendant>(id, name, rarity, baseStat, effects);

    throw runtime_error("Unknown item type: " + type);
}

void FileLoader::loadItemMaster(const string& filePath, vector<shared_ptr<Item>>& itemMasterList) {
    ifstream file(filePath);
    if (!file.is_open()) throw runtime_error("Gagal membuka item.txt");

    itemMasterList.clear();
    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        itemMasterList.push_back(parseItemFromLine(line));
    }
}


void FileLoader::saveItemMaster(const string& filePath, const vector<shared_ptr<Item>>& itemMasterList) {
    ofstream file(filePath);
    if (!file.is_open()) throw runtime_error("Gagal menyimpan item.txt");

    file << "#<Item ID> <Item Name> <Item Type> <Rarity> <Base Stat> <Effects>\n";
    for (const auto& item : itemMasterList) {
        file << item->getItemID() << " "
             << item->getItemName() << " "
             << item->getType() << " "
             << item->getRarity() << " "
             << item->getBaseStat();

        for (const auto& eff : item->getEffects()) {
            file << " " << eff;
        }
        file << "\n";
    }
}

void FileLoader::loadInventory(const string& filePath, Inventory& inventory) {
    ifstream file(filePath);
    if (!file.is_open()) throw runtime_error("Gagal membuka backpack.txt");

    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream iss(line);
        int row, col, qty;
        string itemId;
        iss >> row >> col >> itemId >> qty;
        if (iss.fail()) throw runtime_error("file structure is invalid");
        inventory.setItemAt(row, col, itemId, qty);
    }
}


void FileLoader::saveInventory(const string& filePath, const Inventory& inventory) {
    ofstream file(filePath);
    if (!file.is_open()) throw runtime_error("Gagal menyimpan backpack.txt");

    file << "#<ROW INDEX> <COL INDEX> <ITEM ID> <TOTAL STACK>\n";
    for (int i = 0; i < Inventory::getRowCount(); ++i) {
        for (int j = 0; j < Inventory::getColCount(); ++j) {
            string id = inventory.getItemIDAt(i, j);
            int qty = inventory.getTotalStackAt(i, j);
            if (!id.empty()) {
                file << i << " " << j << " " << id << " " << qty << "\n";
            }
        }
    }
}

void FileLoader::loadEquipment(const string& filePath, Equipment& equipment) {
    ifstream file(filePath);
    if (!file.is_open()) throw runtime_error("Gagal membuka equipment.txt");

    string slot, itemId;
    while (file >> slot >> itemId) {
        if (slot.empty() || itemId.empty()) throw runtime_error("file structure is invalid");
        if (itemId != "-") {
            try {
                equipment.setSlot(slot, Inventory::createItemFromID(itemId));
            } catch (...) {
                throw runtime_error("file structure is invalid");
            }
        }
    }
}


void FileLoader::saveEquipment(const string& filePath, const Equipment& equipment) {
    ofstream file(filePath);
    if (!file.is_open()) throw runtime_error("Gagal menyimpan equipment.txt");

    vector<string> slots = {"Weapon", "Armor_Head", "Armor_Body", "Armor_Foot", "Pendant"};
    for (const auto& slot : slots) {
        file << slot << " " << equipment.getEquippedItemID(slot) << "\n";
    }
}

void FileLoader::loadShop(const string& filePath, Shop<Item>& shop) {
    ifstream file(filePath);
    if (!file.is_open()) throw runtime_error("Gagal membuka shop.txt");

    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream iss(line);
        string name, rarity;
        double baseStat;
        int qty;
        iss >> name >> rarity >> baseStat >> qty;
        if (iss.fail()) throw runtime_error("file structure is invalid");

        for (int i = 0; i < qty; ++i) {
            shop.addStock(name, new Weapon("TMP", name, rarity, baseStat, {}));
        }
    }
}


void FileLoader::saveShop(const string& filePath, const Shop<Item>& shop) {
    ofstream file(filePath);
    if (!file.is_open()) throw runtime_error("Gagal menyimpan shop.txt");

    file << "#<Item Name> <Item Rarity> <Base Price> <Stock>\n";
    for (const auto& [name, qty] : shop.exportShopData()) {
        file << name << " Common 100 " << qty << "\n"; // Adjust as needed
    }
}

void FileLoader::loadMobLoot(const string& filePath, vector<tuple<string, string, double>>& mobLootTable) {
    ifstream file(filePath);
    if (!file.is_open()) throw runtime_error("Gagal membuka mobloot.txt");

    mobLootTable.clear();
    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        istringstream iss(line);
        string mob, itemId;
        double prob;
        iss >> mob >> itemId >> prob;
        mobLootTable.emplace_back(mob, itemId, prob);
    }
}

void FileLoader::saveMobLoot(const string& filePath, const vector<tuple<string, string, double>>& mobLootTable) {
    ofstream file(filePath);
    if (!file.is_open()) throw runtime_error("Gagal menyimpan mobloot.txt");

    file << "#<Mob> <ITEM ID> <PROBABILITY>\n";
    for (const auto& [mob, id, prob] : mobLootTable) {
        file << mob << " " << id << " " << prob << "\n";
    }
}
