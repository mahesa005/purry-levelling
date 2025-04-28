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
#include "../include/item/weapon.hpp"
#include "../include/item/armor.hpp"
#include "../include/item/potion.hpp"
#include "../include/item/pendant.hpp"
#include "../include/inventory/Inventory.hpp"
#include "../include/inventory/Equipment.hpp"

void testShop(Assassin &assassin)
{
    // Player gold
    double playerGold = 10000.0;

    // Buat Shop instance
    Shop<int> weaponShop;

    // Manual restock item ke shop
    weaponShop.restock(); // (kosong, placeholder, jadi kita manual tambah dulu)

    // Tambahkan beberapa item ke stock
    weaponShop.addStock("Excalibur", new Weapon("EXC", "Excalibur", "S", 5000, {"Critical_Strike"}));
    weaponShop.addStock("Dragon Armor", new Armor("DRA", "Dragon Armor", "A", 3000, {"Damage_Reduction", "Reflect"}));
    weaponShop.addStock("Mana Potion", new Potion("MNP", "Mana Potion", "C", 500, {"Health_Regeneration"}));
    weaponShop.addStock("Phoenix Pendant", new Pendant("PHP", "Phoenix Pendant", "B", 2000, {"Health_Regeneration"}));

    // Tampilkan stok awal
    std::cout << "\n=== Shop Stock Awal ===\n";
    weaponShop.displayStock();

    // Simulasi pembelian
    std::cout << "\n=== Membeli Item ===\n";
    std::unique_ptr<Item> boughtItem = weaponShop.buyItem("Excalibur", playerGold);

    if (boughtItem)
    {
        std::cout << "Equip item ke assassin...\n";
        boughtItem->useItem(assassin);
        std::cout << "Player gold sisa: " << playerGold << "\n";
    }

    // Tampilkan kondisi Assassin setelah beli
    std::cout << "\nSetelah membeli dan equip:\n";
    std::cout << assassin.getName() << ": HP=" << assassin.getHealth() << " ATK=" << assassin.getAtkDmg() << " DEF=" << assassin.getDefense() << "\n";

    // Simulasi menjual kembali
    std::cout << "\n=== Menjual Item ===\n";
    weaponShop.sellItem(std::move(boughtItem), playerGold);
    std::cout << "Player gold setelah jual: " << playerGold << "\n";

    // Tampilkan stok setelah beli dan jual
    std::cout << "\n=== Shop Stock Setelah Transaksi ===\n";
    weaponShop.displayStock();
}

int main()
{
    Assassin assassin("Shadow");

    // Cetak kondisi awal
    std::cout
        << "=== Kondisi Awal ===\n";
    std::cout << assassin.getName() << ": HP=" << assassin.getHealth() << " ATK=" << assassin.getAtkDmg() << " DEF=" << assassin.getDefense() << "\n";

    // Buat item
    std::vector<std::string> weaponEffects = {"Critical_Strike"};
    Weapon excalibur("EXC", "Excalibur", "S", 500, weaponEffects);

    std::vector<std::string> armorEffects = {"Damage_Reduction", "Reflect"};
    Armor dragonArmor("DRA", "Dragon Armor", "A", 200, armorEffects);

    std::vector<std::string> potionEffects = {"Health_Regeneration"};
    Potion manaPotion("MNP", "Mana Potion", "C", 0, potionEffects);

    std::vector<std::string> pendantEffects = {"Health_Regeneration"};
    Pendant phoenixPendant("PHP", "Phoenix Pendant", "B", 0, pendantEffects);

    // Gunakan item ke hero
    std::cout << "=== Equip Item ===\n";
    excalibur.display();
    excalibur.useItem(assassin);

    dragonArmor.display();
    dragonArmor.useItem(assassin);

    phoenixPendant.display();
    phoenixPendant.useItem(assassin);

    std::cout << "\nSetelah equip:\n";
    std::cout << assassin.getName() << ": HP=" << assassin.getHealth() << " ATK=" << assassin.getAtkDmg() << " DEF=" << assassin.getDefense() << "\n\n";

    testShop(assassin);

    Inventory inventory; // Creating inventory
    Equipment equipment; // Creating equipment

    std::cout << "\n=== Menambah Item ke Inventory ===\n";
    inventory.addItem(std::make_unique<Weapon>("EXC", "Excalibur", "S", 5000, weaponEffects), 0, 0);
    inventory.addItem(std::make_unique<Armor>("DRA", "Dragon Armor", "A", 3000, armorEffects), 0, 1);
    inventory.addItem(std::make_unique<Potion>("MNP", "Mana Potion", "C", 500, potionEffects), 1, 0);
    inventory.addItem(std::make_unique<Pendant>("PHP", "Phoenix Pendant", "B", 2000, pendantEffects), 1, 1);

    // Display current inventory
    std::cout << "\n=== Tampilkan Inventory ===\n";
    inventory.displayGrid();

    // Equip items using the Equipment system
    std::cout << "\n=== Equip Item ke Equipment ===\n";
    equipment.equipItem(std::make_unique<Weapon>("EXC", "Excalibur", "S", 5000, weaponEffects), assassin);
    equipment.equipItem(std::make_unique<Armor>("DRA", "Dragon Armor", "A", 3000, armorEffects), assassin);
    equipment.equipItem(std::make_unique<Pendant>("PHP", "Phoenix Pendant", "B", 2000, pendantEffects), assassin);

    // Display equipped items
    std::cout << "\n=== Tampilkan Item yang Terpasang ===\n";
    equipment.display();
}