// Driver.cpp
#include <iostream>
#include <vector>
#include <string>

#include "../include/skill/Skill.hpp"
#include "../include/unit/Unit.hpp"
#include "../include/unit/character/Character.hpp"
#include "../include/unit/character/Mage.hpp"
#include "../include/unit/character/Assassin.hpp"
#include "../include/unit/character/Berserker.hpp"
#include "../include/unit/character/Necromancer.hpp"
#include "../include/unit/character/Minion.hpp"
#include "../include/unit/character/Fighter.hpp"
#include <memory>
#include "../include/item/weapon.hpp"
#include "../include/item/armor.hpp"
#include "../include/item/potion.hpp"
#include "../include/item/pendant.hpp"
#include "../include/unit/Unit.hpp"
#include "../include/effect/Effect.hpp"
#include "../include/unit/character/Assassin.hpp"
using namespace std;

#include "../include/shop/Shop.hpp"
#include "../include/shop/ShopItem.hpp"
#include "../include/item/weapon.hpp"
#include "../include/item/armor.hpp"
#include "../include/item/potion.hpp"
#include "../include/item/pendant.hpp"
#include "../include/inventory/Inventory.hpp"
#include "../include/inventory/Equipment.hpp"
#include "../include/item/ItemLoader.hpp"

int main()
{
    std::vector<Item *> items = ItemLoader::loadItemsFromFile("../config/item.txt");

    for (Item *item : items)
    {
        item->displayItem();
    }

    // Effect *babi = new acidicCorosion();
    // Effect *keos = new healByStrength();
    // std::vector<Effect *> effectss = {babi, keos};
    // std::vector<Effect *> effects = {keos};
    // Potion manaPotion("MNP", "Mana Potion", "C", 0, effects);
    // ShopItem manaPotionShop(30, 8, &manaPotion);
    // Weapon excalibur("EXC", "Excalibur", "S", 5, effectss);
    // ShopItem excaliburShop(100, 10, &excalibur);

    // Armor dragonArmor("DRA", "Dragon Armor", "A", 200, effects);
    // ShopItem dragonArmorShop(180, 1, &dragonArmor);
    // Armor fireArmor("FRI", "Fire Armor", "A", 200, effects);
    // ShopItem fireArmorShop(100, 2, &fireArmor);
    // Armor footArmor("FOT", "Foot Armor", "A", 200, effects);
    // ShopItem footArmorShop(80, 8, &footArmor);
    // Pendant phoenixPendant("PHP", "Phoenix Pendant", "B", 0, effectss);
    // ShopItem phoenixPendantShop(82, 9, &phoenixPendant);

    // cout << "==============================Testing semua fungsi item====================================" << endl;
    // cout << "=======Potion=======" << endl;
    // std::cout << manaPotion.getBaseStat() << "\n";
    // std::cout << manaPotion.getDamage() << "\n";
    // std::cout << manaPotion.getDefense() << "\n";
    // for (const auto &e : manaPotion.getEffects())
    // {
    //     e->displayEffect();
    // }
    // std::cout << manaPotion.getIsConsumable() << "\n";
    // std::cout << manaPotion.getItemID() << "\n";
    // std::cout << manaPotion.getItemName() << "\n";
    // std::cout << manaPotion.getRarity() << "\n";
    // std::cout << manaPotion.getScaledStat() << "\n";
    // std::cout << manaPotion.getType() << "\n";
    // manaPotion.displayItem();

    // // Weapon
    // std::cout << "\n[Weapon] Excalibur:\n";
    // std::cout << "BaseStat: " << excalibur.getBaseStat() << "\n";
    // std::cout << "Damage: " << excalibur.getDamage() << "\n";
    // std::cout << "Defense: " << excalibur.getDefense() << "\n";
    // std::cout << "Effects: ";
    // for (const auto &e : excalibur.getEffects())
    // {
    //     e->displayEffect();
    // }
    // std::cout << "\n";
    // std::cout << "IsConsumable: " << (excalibur.getIsConsumable() ? "Yes" : "No") << "\n";
    // std::cout << "ItemID: " << excalibur.getItemID() << "\n";
    // std::cout << "ItemName: " << excalibur.getItemName() << "\n";
    // std::cout << "Rarity: " << excalibur.getRarity() << "\n";
    // std::cout << "ScaledStat: " << excalibur.getScaledStat() << "\n";
    // std::cout << "Type: " << excalibur.getType() << "\n";
    // excalibur.displayItem();

    // // Armor - Dragon Armor
    // std::cout << "\n[Armor] Dragon Armor:\n";
    // std::cout << "BaseStat: " << dragonArmor.getBaseStat() << "\n";
    // std::cout << "Damage: " << dragonArmor.getDamage() << "\n";
    // std::cout << "Defense: " << dragonArmor.getDefense() << "\n";
    // std::cout << "Effects: ";
    // for (const auto &e : dragonArmor.getEffects())
    // {
    //     e->displayEffect();
    // }
    // std::cout << "\n";
    // std::cout << "IsConsumable: " << (dragonArmor.getIsConsumable() ? "Yes" : "No") << "\n";
    // std::cout << "ItemID: " << dragonArmor.getItemID() << "\n";
    // std::cout << "ItemName: " << dragonArmor.getItemName() << "\n";
    // std::cout << "Rarity: " << dragonArmor.getRarity() << "\n";
    // std::cout << "ScaledStat: " << dragonArmor.getScaledStat() << "\n";
    // std::cout << "Type: " << dragonArmor.getType() << "\n";
    // dragonArmor.displayItem();

    // // Armor - Fire Armor
    // std::cout << "\n[Armor] Fire Armor:\n";
    // std::cout << "BaseStat: " << fireArmor.getBaseStat() << "\n";
    // std::cout << "Damage: " << fireArmor.getDamage() << "\n";
    // std::cout << "Defense: " << fireArmor.getDefense() << "\n";
    // std::cout << "Effects: ";
    // for (const auto &e : fireArmor.getEffects())
    // {
    //     e->displayEffect();
    // }
    // std::cout << "\n";
    // std::cout << "IsConsumable: " << (fireArmor.getIsConsumable() ? "Yes" : "No") << "\n";
    // std::cout << "ItemID: " << fireArmor.getItemID() << "\n";
    // std::cout << "ItemName: " << fireArmor.getItemName() << "\n";
    // std::cout << "Rarity: " << fireArmor.getRarity() << "\n";
    // std::cout << "ScaledStat: " << fireArmor.getScaledStat() << "\n";
    // std::cout << "Type: " << fireArmor.getType() << "\n";
    // fireArmor.displayItem();

    // // Armor - Foot Armor
    // std::cout << "\n[Armor] Foot Armor:\n";
    // std::cout << "BaseStat: " << footArmor.getBaseStat() << "\n";
    // std::cout << "Damage: " << footArmor.getDamage() << "\n";
    // std::cout << "Defense: " << footArmor.getDefense() << "\n";
    // std::cout << "Effects: ";
    // for (const auto &e : footArmor.getEffects())
    // {
    //     e->displayEffect();
    // }
    // std::cout << "\n";
    // std::cout << "IsConsumable: " << (footArmor.getIsConsumable() ? "Yes" : "No") << "\n";
    // std::cout << "ItemID: " << footArmor.getItemID() << "\n";
    // std::cout << "ItemName: " << footArmor.getItemName() << "\n";
    // std::cout << "Rarity: " << footArmor.getRarity() << "\n";
    // std::cout << "ScaledStat: " << footArmor.getScaledStat() << "\n";
    // std::cout << "Type: " << footArmor.getType() << "\n";
    // footArmor.displayItem();

    // // Pendant - Phoenix Pendant
    // std::cout << "\n[Pendant] Phoenix Pendant:\n";
    // std::cout << "BaseStat: " << phoenixPendant.getBaseStat() << "\n";
    // std::cout << "Damage: " << phoenixPendant.getDamage() << "\n";
    // std::cout << "Defense: " << phoenixPendant.getDefense() << "\n";
    // std::cout << "Effects: ";
    // for (auto &e : phoenixPendant.getEffects())
    // {
    //     e->displayEffect();
    // }
    // std::cout << "\n";
    // std::cout << "IsConsumable: " << (phoenixPendant.getIsConsumable() ? "Yes" : "No") << "\n";
    // std::cout << "ItemID: " << phoenixPendant.getItemID() << "\n";
    // std::cout << "ItemName: " << phoenixPendant.getItemName() << "\n";
    // std::cout << "Rarity: " << phoenixPendant.getRarity() << "\n";
    // std::cout << "ScaledStat: " << phoenixPendant.getScaledStat() << "\n";
    // std::cout << "Type: " << phoenixPendant.getType() << "\n";
    // phoenixPendant.displayItem();
    // cout << endl;

    // cout << "=========================TESTING EQUIPMENT==========================================" << endl;
    // Assassin assassin("YANTO");
    // Equipment equipment;

    // cout << "==========EQUIP ITEM==========" << endl;
    // cout << "WEAPON" << endl;
    // testing equip item tidak sesuai tempatnya
    // equipment.equipItem("WEAPON", &excalibur, assassin);
    // equipment.equipItem("WEAPON", &phoenixPendant, assassin);
    // equipment.equipItem("WEAPON", &manaPotion, assassin);
    // equipment.equipItem("WEAPON", &fireArmor, assassin);
    // equipment.equipItem("WEAPON", &dragonArmor, assassin);
    // equipment.equipItem("WEAPON", &footArmor, assassin);
    // equipment.display();

    // cout << "ARMOR_HEAD" << endl;
    // equipment.equipItem("ARMOR_HEAD", &excalibur, assassin);
    // equipment.equipItem("ARMOR_HEAD", &phoenixPendant, assassin);
    // equipment.equipItem("ARMOR_HEAD", &manaPotion, assassin);
    // equipment.equipItem("ARMOR_HEAD", &fireArmor, assassin);
    // equipment.equipItem("ARMOR_HEAD", &dragonArmor, assassin);
    // // equipment.equipItem("ARMOR_HEAD", &footArmor, assassin);
    // equipment.display();

    // cout << "ARMOR_BODY" << endl;
    // equipment.equipItem("ARMOR_BODY", &excalibur, assassin);
    // equipment.equipItem("ARMOR_BODY", &phoenixPendant, assassin);
    // equipment.equipItem("ARMOR_BODY", &manaPotion, assassin);
    // equipment.equipItem("ARMOR_BODY", &fireArmor, assassin);
    // equipment.equipItem("ARMOR_BODY", &dragonArmor, assassin);
    // equipment.equipItem("ARMOR_BODY", &footArmor, assassin);
    // equipment.display();

    // cout << "ARMOR_FOOT" << endl;
    // equipment.equipItem("ARMOR_FOOT", &excalibur, assassin);
    // equipment.equipItem("ARMOR_FOOT", &phoenixPendant, assassin);
    // equipment.equipItem("ARMOR_FOOT", &manaPotion, assassin);
    // equipment.equipItem("ARMOR_FOOT", &fireArmor, assassin);
    // // equipment.equipItem("ARMOR_FOOT", &dragonArmor, assassin);
    // // equipment.equipItem("ARMOR_FOOT", &footArmor, assassin);
    // equipment.display();

    // cout << "PENDANT" << endl;
    // equipment.equipItem("PENDANT", &excalibur, assassin);
    // equipment.equipItem("PENDANT", &phoenixPendant, assassin);
    // equipment.equipItem("PENDANT", &manaPotion, assassin);
    // equipment.equipItem("PENDANT", &fireArmor, assassin);
    // equipment.equipItem("PENDANT", &dragonArmor, assassin);
    // equipment.equipItem("PENDANT", &footArmor, assassin);
    // equipment.display();

    // DEBUG EQUIP ITEM
    // BELOM DIKELOMPOKIN BERDASARKAN SLOTS YANG BENAR
    // MASIH BISA PAKE POTION
    // MASIH BISA KE DOUBLE PAKENYA, KALO DI EQUIP MASIH BISA DI EQUIP ULANG

    // cout << "===========UNEQUIP ITEM==============" << endl;
    // cout << "WEAPON" << endl;
    // testing equip item tidak sesuai tempatnya
    // equipment.unequipItem("WEAPON", assassin);
    // equipment.unequipItem("WEAPON", assassin);
    // equipment.display();
    // equipment.unequipItem("ARMOR_HEAD", assassin);
    // equipment.unequipItem("ARMOR_HEAD", assassin);
    // equipment.display();
    // equipment.unequipItem("ARMOR_BODY", assassin);
    // equipment.unequipItem("ARMOR_BODY", assassin);
    // equipment.display();
    // equipment.unequipItem("ARMOR_FOOT", assassin);
    // equipment.unequipItem("ARMOR_FOOT", assassin);
    // equipment.display();
    // equipment.unequipItem("PENDANT", assassin);
    // equipment.unequipItem("PENDANT", assassin);
    // equipment.display();

    // DEBUG UNEQUIP ITEM
    // NO ERROR

    // cout << "==============================TESTING SHOP ITEM===============================" << endl;
    // // === TEST GETTERS ===
    // std::cout << "[GETTERS]" << std::endl;
    // std::cout << "Mana Potion stock: " << manaPotionShop.getStock() << std::endl;
    // std::cout << "Excalibur base price: " << excaliburShop.getbasePrice() << std::endl;
    // std::cout << "Dragon Armor item name: " << dragonArmorShop.getItem()->getItemName() << std::endl;

    // === TEST addStock ===
    // std::cout << "\n[ADD STOCK]" << std::endl;
    // manaPotionShop.addStock(5);
    // std::cout << "New Mana Potion stock: " << manaPotionShop.getStock() << std::endl;

    // // === TEST removeStock ===
    // std::cout << "\n[REMOVE STOCK]" << std::endl;
    // excaliburShop.removeStock(3);
    // std::cout << "Excalibur remaining stock: " << excaliburShop.getStock() << std::endl;

    // // === TEST setStock ===
    // std::cout << "\n[SET STOCK]" << std::endl;
    // dragonArmorShop.setStock(15);
    // std::cout << "Dragon Armor new stock: " << dragonArmorShop.getStock() << std::endl;

    // // === TEST getBuyPrice and getSellPrice ===
    // std::cout << "\n[PRICING]" << std::endl;
    // double base = manaPotionShop.getbasePrice();
    // std::cout << "Buy Price: " << manaPotionShop.getBuyPrice(base) << std::endl;
    // std::cout << "Sell Price: " << manaPotionShop.getSellPrice(base) << std::endl;

    // cout << "==========================TEST INVENTORY=======================" << endl;
    // Inventory<Item> inventory;

    // inventory.addItem(&excalibur, 9);
    // inventory.addItem(&footArmor, 3);
    // inventory.displayGrid();
    // inventory.removeItem(&excalibur, 0);
    // inventory.displayGrid();
    // std::cout << "\n[TEST 1] Tambah item valid\n";
    // inventory.displayGrid();
    // inventory.addItem(&excalibur, 10);
    // inventory.addItem(&manaPotion, 5);
    // inventory.addItem(&dragonArmor, 1);
    // inventory.displayGrid();

    // std::cout << "\n[TEST 2] Tambah item dengan stock negatif (harus gagal)\n";
    // inventory.addItem(&fireArmor, -3);

    // std::cout << "\n[TEST 3] Tambah item yang sama (harus stacking)\n";
    // inventory.addItem(&excalibur, 2048); // akan stack ke slot sama jika cukup

    // std::cout << "\n[TEST 4] Inventory penuh (simulasi)\n";
    // for (int i = 0; i < ROWS * COLS; ++i)
    // {
    //     inventory.addItem(&footArmor, 1);
    // }

    // std::cout << "\n[TEST 5] Display inventory grid:\n";
    // inventory.displayGrid();

    // int stock = manaPotionShop.getStock();
    // inventory.addItem(manaPotionShop.getItem(), stock);
    // manaPotionShop.setStock(stock);

    // testing additem minus (done)
    // testing additem >= 64 (done)
    // testing removeitem minus (done)
    // testing removeitem lebih dari stock (done)

    // Shop shop;
    // shop.addStock(&manaPotionShop, 10);
    // shop.addStock(&excaliburShop, 5);
    // shop.addStock(&dragonArmorShop, 3);
    // shop.addStock(&dragonArmorShop, 3);

    // // Display Shop Items
    // std::cout << "Shop Stock:" << std::endl;
    // shop.displayStock();

    // // Create Character and Inventory

    // // Testing Buying and Selling items
    // std::cout << "\nBuying items from shop..." << std::endl;
    // shop.buyItem("MNP", assassin, inventory, 5); // Buy 5 Mana Potions
    // shop.buyItem("EXC", assassin, inventory, 2); // Buy 2 Excalibur

    // // Show Inventory after buying
    // std::cout << "\nInventory after buying:" << std::endl;
    // inventory.displayGrid();

    // // Testing Selling Items
    // std::cout << "\nSelling items back to shop..." << std::endl;
    // shop.sellItem(manaPotion, assassin, inventory, 2); // Sell 2 Mana Potions
    // shop.sellItem(excalibur, assassin, inventory, 1);  // Sell 1 Excalibur
    // shop.sellItem(footArmor, assassin, inventory, 1);
    // // Show Inventory after selling
    // std::cout << "\nInventory after selling:" << std::endl;
    // inventory.displayGrid();
    // cout << endl;

    // // Final shop stock after transactions
    // std::cout << "\nFinal Shop Stock:" << std::endl;
    // shop.displayStock();

    // -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --
}
