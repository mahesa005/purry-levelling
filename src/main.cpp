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

#include "../include/shop/Shop.hpp" // Pastikan ada Shop.hpp
#include "../include/shop/ShopItem.hpp"
#include "../include/item/weapon.hpp"
#include "../include/item/armor.hpp"
#include "../include/item/potion.hpp"
#include "../include/item/pendant.hpp"
#include "../include/inventory/Inventory.hpp"
#include "../include/inventory/Equipment.hpp"

// void testShop(Assassin &assassin)
// {
//     // Player gold
//     double playerGold = 10000.0;

//     // Buat Shop instance
//     // Shop<int> weaponShop;

//     // Manual restock item ke shop
//     weaponShop.restock(); // (kosong, placeholder, jadi kita manual tambah dulu)

//     // Tambahkan beberapa item ke stock;

//     // Tampilkan stok awal
//     std::cout << "\n=== Shop Stock Awal ===\n";
//     weaponShop.displayStock();

//     // Simulasi pembelian
//     std::cout << "\n=== Membeli Item ===\n";
//     std::unique_ptr<Item> boughtItem = weaponShop.buyItem("Excalibur", playerGold);

//     if (boughtItem)
//     {
//         std::cout << "Equip item ke assassin...\n";
//         boughtItem->useItem(assassin);
//         std::cout << "Player gold sisa: " << playerGold << "\n";
//     }

//     // Tampilkan kondisi Assassin setelah beli
//     std::cout << "\nSetelah membeli dan equip:\n";
//     std::cout << assassin.getName() << ": HP=" << assassin.getHealth() << " ATK=" << assassin.getAtkDmg() << " DEF=" << assassin.getDefense() << "\n";

//     // Simulasi menjual kembali
//     std::cout << "\n=== Menjual Item ===\n";
//     weaponShop.sellItem(std::move(boughtItem), playerGold);
//     std::cout << "Player gold setelah jual: " << playerGold << "\n";

//     // Tampilkan stok setelah beli dan jual
//     std::cout << "\n=== Shop Stock Setelah Transaksi ===\n";
//     weaponShop.displayStock();
// }

int main()
{
    Necromancer necromancer("Shadow");

    // Cetak kondisi awal
    std::cout << "=== Kondisi Awal ===\n";
    std::cout << necromancer.getName()
              << ": HP=" << necromancer.getHealth()
              << " ATK=" << necromancer.getAtkDmg()
              << " DEF=" << necromancer.getDefense() << "\n";

    // Buat item
    Effect *babi = new acidicCorosion();

    Effect *keos = new healByStrength();
    std::vector<Effect *> effectss = {babi, keos};
    std::vector<Effect *> effects = {keos};

    Potion manaPotion("MNP", "Mana Potion", "C", 0, effects);

    Weapon excalibur("EXC", "Excalibur", "S", 500, effectss);
    for (auto effect : excalibur.getEffects())
    {
        effect->displayEffect();
    }
    for (auto effect : manaPotion.getEffects())
    {
        effect->displayEffect();
    }

    Necromancer dummy("dummy");
    dummy.setHealth(1000000);
    dummy.displayInfo();

    cout << "============useitem==================" << endl;
    excalibur.useItem(necromancer, dummy);
    cout << "====================================" << endl;
    manaPotion.useItem(necromancer);
    cout << "===========================================" << endl;

    necromancer.attack(dummy);

    dummy.displayInfo();

    // auto dragonArmor = std::make_unique<Item>("DRA", "Dragon Armor", "A", 200, effects);

    // auto fireArmor = std::make_unique<Armor>("FRI", "Fire Armor", "A", 200, effects);

    // auto footArmor = std::make_unique<Armor>("FOT", "Foot Armor", "A", 200, effects);

    // std::vector<std::string> pendantEffects = {"Health_Regeneration"};
    // auto phoenixPendant = std::make_unique<Pendant>("PHP", "Phoenix Pendant", "B", 0, pendantEffects);

    // Buat Equipment dan pasang ke Assassin
    Equipment equipment;

    // std::cout << "\n=== Equip Item ===\n";
    // equipment.equipItem("ARMOR_BODY", std::move(dragonArmor), necromancer);
    // equipment.equipItem("PENDANT", std::move(phoenixPendant), necromancer);
    // equipment.equipItem("ARMOR_FOOT", std::move(footArmor), necromancer);
    // equipment.equipItem("ARMOR_HEAD", std::move(fireArmor), necromancer);

    // // Tampilkan setelah dipasang
    // std::cout << "\nSetelah equip:\n";
    // std::cout << necromancer.getName()
    //           << ": HP=" << necromancer.getHealth()
    //           << " ATK=" << necromancer.getAtkDmg()
    //           << " DEF=" << necromancer.getDefense() << "\n";

    // std::cout << "\n=== Display Equipment ===\n";
    // equipment.display();

    // Berserker targetBerserker("TargetDummyBerserker");
    // targetBerserker.setHealth(2500); // Set a custom health value for the target Berserker

    // targetBerserker.setHealth(10000);
    // necromancer.attack(targetBerserker);
    // targetBerserker.displayInfo();

    // targetBerserker.attack(necromancer);
    // necromancer.displayInfo();

    // Uji unequip
    std::cout << "\n=== Unequip Weapon ===\n";
    equipment.unequipItem("WEAPON", necromancer);

    // std::cout << necromancer.getName()
    //           << ": HP=" << necromancer.getHealth()
    //           << " ATK=" << necromancer.getAtkDmg()
    //           << " DEF=" << necromancer.getDefense() << "\n";

    std::cout << "\n=== Display Equipment ===\n";
    equipment.display();

    // necromancer.attack(targetBerserker);
    // targetBerserker.displayInfo();
    // Assassin player("Edge");
    // player.addCharacterGold(10000); // Set uang awal

    // Buat item
    // std::vector<std::string> weaponEffects = {"Critical_Strike"};
    // auto excalibur = std::make_unique<Weapon>("EXC", "Excalibur", "S", 500, weaponEffects);

    // std::vector<std::string> armorEffects = {"Damage_Reduction", "Reflect"};
    // auto dragonArmor = std::make_unique<Armor>("DRA", "Dragon Armor", "A", 200, armorEffects);

    // std::vector<std::string> pendantEffects = {"Health_Regeneration"};
    // auto phoenixPendant = std::make_unique<Pendant>("PHP", "Phoenix Pendant", "B", 0, pendantEffects);

    // std::vector<std::string> potionEffects = {"Heal"};
    // auto healingPotion = std::make_unique<Potion>("HP1", "Healing Potion", "D", 0, potionEffects);

    // Buat Shop dan tambahkan stock
    // Shop shop;

    // shop.addStock("EXC", std::move(excalibur), 1, 50);
    // shop.addStock("DRA", std::move(dragonArmor), 2, 200);
    // shop.addStock("PHP", std::move(phoenixPendant), 3, 30);
    // shop.addStock("HP1", std::move(healingPotion), 5, 20);

    // // Tampilkan stock awal
    // std::cout << "\n=== Stock Awal Shop ===\n";
    // shop.displayStock();

    // Player beli item
    // std::cout << "\n=== Player Membeli Dragon Armor ===\n";
    // auto boughtItem = shop.buyItem("DRA", player);

    // if (boughtItem)
    // {
    //     std::cout << "Item berhasil dibeli!\n";
    //     // Misalnya langsung equip kalau jenisnya armor
    //     // equipment.equipItem("ARMOR_BODY", std::move(boughtItem), player);
    // }
    // else
    // {
    //     std::cout << "Gagal membeli item.\n";
    // }

    // Tampilkan sisa uang player
    // std::cout << "\nGold player sekarang: " << player.getCharacterGold() << "\n";

    // // Player jual item kembali (simulasi)
    // std::cout << "\n=== Player Menjual Kembali Dragon Armor ===\n";
    // shop.sellItem(std::move(boughtItem), player);

    // std::cout << "\nGold player sekarang: " << player.getCharacterGold() << "\n";

    // // Tampilkan stock akhir
    // std::cout << "\n=== Stock Akhir Shop ===\n";
    // shop.displayStock();

    // -----------------------------------------------------------------------------------------------------------------------------------------------------------------
    // Assassin assassin("Shadow");

    // // Cetak kondisi awal
    // std::cout
    //     << "=== Kondisi Awal ===\n";
    // std::cout << necromancer.getName() << ": HP=" << necromancer.getHealth() << " ATK=" << necromancer.getAtkDmg() << " DEF=" << necromancer.getDefense() << "\n";

    // // Buat item
    // std::vector<std::string> weaponEffects = {"Critical_Strike"};
    // Weapon excalibur("EXC", "Excalibur", "S", 500, weaponEffects);

    // std::vector<std::string> armorEffects = {"Damage_Reduction", "Reflect"};
    // Armor dragonArmor("DRA", "Dragon Armor", "A", 200, armorEffects)

    // std::vector<std::string> pendantEffects = {"Health_Regeneration"};
    // Pendant phoenixPendant("PHP", "Phoenix Pendant", "B", 0, pendantEffects);

    // Gunakan item ke hero
    // std::cout
    //     << "=== Equip Item ===\n";
    // excalibur->displayItem();
    // // excalibur.useItem(necromancer);
    // // dragonArmor.useItem(necromancer);

    // phoenixPendant->displayItem();
    // phoenixPendant.useItem(necromancer);

    std::cout << "\nSetelah equip:\n";
    std::cout << necromancer.getName() << ": HP=" << necromancer.getHealth() << " ATK=" << necromancer.getAtkDmg() << " DEF=" << necromancer.getDefense() << "\n\n";

    // testShop(assassin);

    // Inventory inventory; // Creating inventory
    // Equipment equipment; // Creating equipment

    // std::cout << "\n=== Menambah Item ke Inventory ===\n";
    // inventory.addItem(std::make_unique<Weapon>("EXC", "Excalibur", "S", 5000, weaponEffects), 0, 0);
    // inventory.addItem(std::make_unique<Armor>("DRA", "Dragon Armor", "A", 3000, armorEffects), 0, 1);
    // inventory.addItem(std::make_unique<Potion>("MNP", "Mana Potion", "C", 500, potionEffects), 1, 0);
    // inventory.addItem(std::make_unique<Pendant>("PHP", "Phoenix Pendant", "B", 2000, pendantEffects), 1, 1);

    // // Display current inventory
    // std::cout << "\n=== Tampilkan Inventory ===\n";
    // inventory.displayGrid();

    // // Equip items using the Equipment system
    // std::cout << "\n=== Equip Item ke Equipment ===\n";
    // equipment.equipItem(std::make_unique<Weapon>("EXC", "Excalibur", "S", 5000, weaponEffects), assassin);
    // equipment.equipItem(std::make_unique<Armor>("DRA", "Dragon Armor", "A", 3000, armorEffects), assassin);
    // equipment.equipItem(std::make_unique<Pendant>("PHP", "Phoenix Pendant", "B", 2000, pendantEffects), assassin);

    // // Display equipped items
    // std::cout << "\n=== Tampilkan Item yang Terpasang ===\n";
    // equipment.display();
}
