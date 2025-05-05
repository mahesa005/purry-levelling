#ifndef FILELOADER_HPP
#define FILELOADER_HPP

#include <vector>
#include <string>
#include <tuple>
#include <memory>

#include "../inventory/Inventory.hpp"     
#include "../shop/Shop.hpp"               
#include "../inventory/Equipment.hpp"     
#include "../item/Item.hpp"               

class FileLoader {
public:
    static void loadItemMaster(const std::string& filePath, std::vector<std::shared_ptr<Item>>& itemMasterList);
    static void saveItemMaster(const std::string& filePath, const std::vector<std::shared_ptr<Item>>& itemMasterList);

    static void loadInventory(const std::string& filePath, Inventory<Item>& inventory);
    static void saveInventory(const std::string& filePath, const Inventory<Item>& inventory);

    static void loadEquipment(const std::string& filePath, Equipment& equipment);
    static void saveEquipment(const std::string& filePath, const Equipment& equipment);

    static void loadShop(const std::string &filePath, Shop &shop, vector<shared_ptr<Item>> &itemMasterList);
    static void saveShop(const std::string& filePath, const Shop& shop);

    static void loadMobLoot(const std::string& filePath, std::vector<std::tuple<std::string, std::string, double>>& mobLootTable);
    static void saveMobLoot(const std::string& filePath, const std::vector<std::tuple<std::string, std::string, double>>& mobLootTable);
};

#endif