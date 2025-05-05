#include "io/SaveManager.hpp"
#include "io/FileLoader.hpp"
#include "inventory/Inventory.hpp"
#include "inventory/Equipment.hpp"
#include "shop/Shop.hpp"
#include "item/Item.hpp"
#include <filesystem>
#include <vector>
#include <tuple>
#include <memory>
#include <iostream>
#include "globals.hpp"

extern Inventory<Item> playerInventory;
extern Equipment playerEquipment;
extern Shop gameShop;
extern std::vector<std::tuple<std::string, std::string, double>> mobLootTable;
extern std::vector<std::shared_ptr<Item>> itemMasterList;

void SaveManager::saveState(const std::string& directoryPath) {
    if (!std::filesystem::exists(directoryPath)) {
        std::cerr << "[ERROR] Lokasi berkas tidak valid!\n";
        return;
    }
    
    try {
        FileLoader::saveInventory(directoryPath + "/backpack.txt", playerInventory);
        FileLoader::saveEquipment(directoryPath + "/equipment.txt", playerEquipment);
        FileLoader::saveShop(directoryPath + "/shop.txt", gameShop);
        FileLoader::saveMobLoot(directoryPath + "/mobloot.txt", mobLootTable);
        FileLoader::saveItemMaster(directoryPath + "/item.txt", itemMasterList);
        std::cout << "[SUKSES] State permainan berhasil disimpan!\n";
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] Gagal menyimpan state: " << e.what() << std::endl;
    }
}

void SaveManager::loadState(const std::string& directoryPath) {
    if (!std::filesystem::exists(directoryPath)) {
        std::cerr << "[ERROR] Lokasi berkas tidak valid!\n";
        return;
    }
    
    try {
        FileLoader::loadItemMaster(directoryPath + "/item.txt", itemMasterList);
        FileLoader::loadInventory(directoryPath + "/backpack.txt", playerInventory);
        FileLoader::loadEquipment(directoryPath + "/equipment.txt", playerEquipment);
        FileLoader::loadShop(directoryPath + "/shop.txt", gameShop,itemMasterList);
        FileLoader::loadMobLoot(directoryPath + "/mobloot.txt", mobLootTable);
        std::cout << "[SUKSES] State permainan berhasil dimuat!\n";
    } catch (const std::exception& e) {
        std::cerr << "[ERROR] Gagal memuat state: " << e.what() << std::endl;
    }
}