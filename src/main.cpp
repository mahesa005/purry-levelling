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

int main()
{
    // std::vector<Effect *> effects; // Kosong untuk testing awal

    // // === Membuat Item ===
    // auto sword1 = std::make_unique<Weapon>("WPN001", "Iron Sword", "E", 10, effects);
    // auto sword2 = std::make_unique<Weapon>("WPN001", "Iron Sword", "E", 10, effects); // ID sama -> harus bisa stack
    // auto armor1 = std::make_unique<Armor>("ARM001", "Steel Armor", "D", 20, effects);
    // auto potion1 = std::make_unique<Potion>("POT001", "Healing Potion", "C", 0, effects);
    // auto pendant1 = std::make_unique<Pendant>("PND001", "Phoenix Pendant", "B", 0, effects);

    // // === Inventory Test ===
    // Inventory<Weapon> weaponInventory;
    // Inventory<Armor> armorInventory;
    // Inventory<Potion> potionInventory;
    // Inventory<Pendant> pendantInventory;

    // std::cout << "\n>> Menambahkan Weapon (stacking test)" << std::endl;
    // weaponInventory.addItem(std::move(sword1), 0, 0);
    // weaponInventory.addItem(std::move(sword2), 0, 0); // Stack ke slot sama
    // weaponInventory.displayGrid();

    // std::cout << "\n>> Menambahkan Armor" << std::endl;
    // armorInventory.addItem(std::move(armor1), 0, 1);
    // armorInventory.displayGrid();

    // std::cout << "\n>> Menambahkan Potion" << std::endl;
    // potionInventory.addItem(std::move(potion1), 0, 2);
    // potionInventory.displayGrid();

    // std::cout << "\n>> Menambahkan Pendant" << std::endl;
    // pendantInventory.addItem(std::move(pendant1), 0, 3);
    // pendantInventory.displayGrid();

    // // === ShopItem Test ===
    // std::cout << "\n>> Testing ShopItem pricing & stok" << std::endl;
    // auto testItem = std::make_unique<Weapon>("WPN002", "Excalibur", "S", 100, effects);
    // ShopItem shopItem(100, 5, testItem.get());

    // std::cout << "Item: " << testItem->getItemName() << std::endl;
    // std::cout << "Buy Price: " << shopItem.getBuyPrice(shopItem.getbasePrice()) << std::endl;
    // std::cout << "Sell Price: " << shopItem.getSellPrice(shopItem.getbasePrice()) << std::endl;

    Necromancer necromancer("Shadow");
    Necromancer dummy("dummy");
    dummy.setHealth(1000);

    // // Cetak kondisi awal
    // std::cout << "=== Kondisi Awal ===\n";
    // std::cout << necromancer.getName()
    //           << ": HP=" << necromancer.getHealth()
    //           << " ATK=" << necromancer.getAtkDmg()
    //           << " DEF=" << necromancer.getDefense() << endl;

    // // dummy.displayInfo();

    // Buat item
    Effect *babi = new acidicCorosion();
    Effect *keos = new healByStrength();
    std::vector<Effect *> effectss = {babi, keos};
    std::vector<Effect *> effects = {keos};
    Potion manaPotion("MNP", "Mana Potion", "C", 0, effects);
    Weapon excalibur("EXC", "Excalibur", "S", 5, effectss);
    ShopItem shopitem(100, 10, &excalibur);

    // std::cout
    //     << "Item: " << excalibur.getItemName() << std::endl;
    // std::cout << "Rarity: " << excalibur.getRarity() << std::endl;
    // std::cout << "Buy Price: " << shopitem.getBuyPrice(shopitem.getbasePrice()) << std::endl;
    // std::cout << "Sell Price: " << shopitem.getSellPrice(shopitem.getbasePrice()) << std::endl;

    Armor dragonArmor("DRA", "Dragon Armor", "A", 200, effects);
    ShopItem dragonArmoritem(180, 1, &dragonArmor);
    Armor fireArmor("FRI", "Fire Armor", "A", 200, effects);
    Armor footArmor("FOT", "Foot Armor", "A", 200, effects);
    Pendant phoenixPendant("PHP", "Phoenix Pendant", "B", 0, effectss);

    Equipment equipment;
    // std::cout << "\n=== Equip Item ===\n";
    // equipment.equipItem("ARMOR_BODY", std::move(dragonArmor), necromancer);
    // // equipment.equipItem("PENDANT", std::move(phoenixPendant), necromancer);
    // // equipment.equipItem("ARMOR_FOOT", std::move(footArmor), necromancer);
    // // equipment.equipItem("ARMOR_HEAD", std::move(fireArmor), necromancer);

    // // Cetak kondisi setelah equip
    // std::cout << "=== Kondisi equip ===\n";
    // std::cout << necromancer.getName()
    //           << ": HP=" << necromancer.getHealth()
    //           << " ATK=" << necromancer.getAtkDmg()
    //           << " DEF=" << necromancer.getDefense() << "\n";

    // // for (auto effect : excalibur.getEffects())
    // // {
    // //     effect->displayEffect();
    // // }
    // // for (auto effect : manaPotion.getEffects())
    // // {
    // //     effect->displayEffect();
    // // }

    // cout << "============useitem==================" << endl;
    // excalibur.useItem(necromancer, dummy);
    // cout << "====================================" << endl;
    // manaPotion.useItem(necromancer);
    // cout << "===========================================" << endl;

    // necromancer.attack(dummy);
    // dummy.attack(necromancer);
    // // dummy.displayInfo();

    Inventory<Armor> inv;

    // Tambah item ke inventory
    //     << "Menambahkan Iron Sword ke (0,0)\n";
    // if ()
    // {
    //     std::cout << "Berhasil menambahkan Battle Axe ke (0,1)" << std::endl;
    // }
    // else
    // {
    //     std::cout << "Gagal menambahkan Battle Axe ke (0,1)" << std::endl;
    // }

    // inv.addItem(dragonArmor, 0, 0);
    // // cout << dragonArmorItem.getStock();
    inv.addItem(&dragonArmor, 1);
    inv.addItem(&dragonArmor, 1); // udah di equip
    inv.addItem(&footArmor, 1);
    // Tampilkan inventory
    inv.displayGrid();

    inv.removeItem(&dragonArmor, 3);
    inv.displayGrid();

    // Tampilkan setelah dipasang
    // std::cout << "\nSetelah equip:\n";
    // std::cout << necromancer.getName()
    //           << ": HP=" << necromancer.getHealth()
    //           << " ATK=" << necromancer.getAtkDmg()
    //           << " DEF=" << necromancer.getDefense() << "\n";

    // equipment.display();

    // Berserker targetBerserker("TargetDummyBerserker");
    // targetBerserker.setHealth(2500); // Set a custom health value for the target Berserker

    // targetBerserker.setHealth(10000);
    // necromancer.attack(targetBerserker);
    // targetBerserker.displayInfo();

    // targetBerserker.attack(necromancer);
    // necromancer.displayInfo();

    // Uji unequip
    // std::cout << "\n=== Unequip Weapon ===\n";
    // equipment.unequipItem("WEAPON", necromancer);
    // equipment.unequipItem("ARMOR_BODY", necromancer);

    // std::cout << necromancer.getName()
    //           << ": HP=" << necromancer.getHealth()
    //           << " ATK=" << necromancer.getAtkDmg()
    //           << " DEF=" << necromancer.getDefense() << "\n";

    // inv.addItem(std::move(dragonArmor), 0, 0);

    // inv.displayGrid();
    // std::cout
    //     << "\n=== Display Equipment ===\n";
    // equipment.display();

    // necromancer.attack(targetBerserker);
    // targetBerserker.displayInfo();
    // Assassin player("Edge");

    // -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -
}
