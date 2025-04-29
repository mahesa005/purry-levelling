<<<<<<< HEAD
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
=======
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
#include "../include/unit/character/Fighter.hpp"
#include "../include/unit/mob/Mob.hpp"
#include "../include/unit/mob/BossMob.hpp"

using namespace std;

// int main()
// {
//     // using std::cout;
//     // using std::endl;

//     // Effect *someEffect = other.effect->clone();
//     // std::cout << "Cloning effect: " << typeid(*other.effect).name() << std::endl; // Untuk debug
//     // target.addActiveEffect(someEffect);

//     // 1) Buat semua karakter
//     // std::cout << "Starting the game...\n";

//     Fighter fighter("SiPetarung");
//     std::cout << "Fighter created: " << fighter.getName() << "\n";

//     Mage mage("SiPenyihir");
//     std::cout << "Mage created: " << mage.getName() << "\n";
//     Assassin assassin("SiPembunuh");
//     Berserker berserker("SiPengamuk");
//     Necromancer necro("SiNecro");

//     // 2) Tampilkan skill unik pertama masing‐masing
//     cout << "-- Skill Unik Setiap Karakter --\n";
//     cout << fighter.getName() << ": " << fighter.getSkills().front().getName() << "\n";
//     cout << mage.getName() << ": " << mage.getSkills().front().getName() << "\n";
//     // cout << assassin.getName() << ": " << assassin.getSkills().front().getName() << "\n";
//     cout << berserker.getName() << ": " << berserker.getSkills().front().getName() << "\n";
//     cout << necro.getName() << ": " << necro.getSkills().front().getName() << "\n\n";

//     // 3) Cetak status awal (HP / Mana)
//     cout << "-- Status Awal --\n";
//     cout << fighter.getName() << " HP=" << fighter.getHealth() << " Mana=" << fighter.getCurrMana() << "\n";
//     cout << mage.getName() << " HP=" << mage.getHealth() << " Mana=" << mage.getCurrMana() << "\n";
//     cout << assassin.getName() << " HP=" << assassin.getHealth() << " Mana=" << assassin.getCurrMana() << "\n";
//     cout << berserker.getName() << " HP=" << berserker.getHealth() << " Mana=" << berserker.getCurrMana() << "\n";
//     cout << necro.getName() << " HP=" << necro.getHealth() << " Mana=" << necro.getCurrMana() << "\n\n";

//     // 4) Masing‐masing pakai skill ke target contoh
//     cout << "-- Menggunakan Skill --\n";

//     // Fighter “Second Wind” heal -> target diri sendiri
//     fighter.useSkill(&fighter.getSkills().front(), fighter);
//     cout << fighter.getName()
//          << " HP=" << fighter.getHealth()
//          << " Mana=" << fighter.getCurrMana() << "\n\n";

//     // Mage “Fireball” -> target Assassin
//     mage.useSkill(&mage.getSkills().front(), assassin);
//     cout << assassin.getName()
//          << " HP=" << assassin.getHealth()
//          << " | " << mage.getName()
//          << " Mana=" << mage.getCurrMana() << "\n\n";

//     // Assassin “Sneaky Stab” -> target Berserker
//     // assassin.useSkill(&assassin.getSkills().front(), berserker);
//     // cout << berserker.getName()
//     //      << " HP=" << berserker.getHealth()
//     //      << " | " << assassin.getName()
//     //      << " Mana=" << assassin.getCurrMana() << "\n\n";

//     // Berserker “Berserker Rage” -> target Necromancer
//     berserker.useSkill(&berserker.getSkills().front(), necro);
//     cout << necro.getName()
//          << " HP=" << necro.getHealth()
//          << " | " << berserker.getName()
//          << " Mana=" << berserker.getCurrMana() << "\n\n";

//     // Necromancer “Life Steal” -> target Fighter
//     necro.useSkill(&necro.getSkills().front(), fighter);
//     cout << fighter.getName()
//          << " HP=" << fighter.getHealth()
//          << " | " << necro.getName()
//          << " Mana=" << necro.getCurrMana() << "\n\n";

//     // 5) Tes summon minion: pakai attack berulang‐ulang sampai minion keluar
//     cout << "-- Uji Coba Summon Minion (Necromancer) --\n";
//     for (int i = 0; i < 3; i++)
//     {
//         necro.attack(fighter);
//         cout << fighter.getName()
//              << " HP=" << fighter.getHealth() << "\n";
//     }
//     // // Jika minion muncul, kita asumsikan minion menyerang otomatis pada attack berikutnya

//         // 6) Tes untuk Mob
//         cout << "\n-- Uji Coba Mob --\n";

//         // Membuat beberapa Mob
//         Slime slime(5);
//         Goblin goblin(10);
//         Skeleton skeleton(15);
//         Orc orc(20);
    
//         // Menyimpan semua Mob dalam vector
//         vector<Mob*> mobs = {&slime, &goblin, &skeleton, &orc};
    
//         // Menampilkan status awal setiap Mob
//         cout << "-- Status Awal Mob --\n";
//         for (size_t i = 0; i < mobs.size(); i++) {
//             cout << "\n--- Mob " << (i + 1) << " ---" << endl;
//             mobs[i]->displayMob();
//         }
//         // cout << "\n-- Status Awal Mob --\n";
//         // slime.addActiveEffect(new acidicCorosion());
//         // vector<Effect*> activeEffects = slime.getActiveEffects();

//         // for (size_t i = 0; i < activeEffects.size(); i++) {
//         //     activeEffects[i]->displayEffect();
//         // }
    
//         // Tes penggunaan skill oleh setiap Mob
//         cout << "\n-- Mob Menggunakan Skill --\n";
//         slime.useSkill(&slime.getSkills().front(), goblin);
//         goblin.useSkill(&goblin.getSkills().front(), skeleton);
//         skeleton.useSkill(&skeleton.getSkills().front(), orc);
//         orc.useSkill(&orc.getSkills().front(), slime);
    
//         // Tes aksi turn untuk setiap Mob
//         cout << "\n-- Mob Melakukan Aksi (Turn) --\n";
//         for (size_t i = 0; i < mobs.size(); i++) {
//             mobs[i]->turn(*mobs[(i + 1) % mobs.size()]); // Target adalah Mob berikutnya dalam daftar
//         }
    
//         // Tes level up untuk setiap Mob
//         cout << "\n-- Mob Level Up --\n";
//         for (size_t i = 0; i < mobs.size(); i++) {
//             mobs[i]->levelUp(mobs[i]->getLevel() + 5); // Naikkan level setiap Mob sebanyak 5
//         }
    
//         // Menampilkan status akhir setiap Mob
//         cout << "\n-- Status Akhir Mob --\n";
//         for (size_t i = 0; i < mobs.size(); i++) {
//             cout << "\n--- Mob " << (i + 1) << " ---" << endl;
//             mobs[i]->displayMob();
//         }
//     return 0;
// }

int main() {
     // Membuat karakter dan mob
     Fighter fighter("SiPetarung");
     Slime slime(5);
 
     cout << "-- Pertarungan Dimulai --" << endl;
     cout << fighter.getName() << " vs " << slime.getName() << endl;
 
     // Loop pertarungan
     while (fighter.getHealth() > 0 && slime.getHealth() > 0) {
         cout << "\n--- Giliran Fighter ---" << endl;
         if (fighter.getCurrMana() >= fighter.getSkills().front().getManaCost()) {
             fighter.useSkill(&fighter.getSkills().front(), slime);
             
         } else {
             fighter.attack(slime);
         }
 
         if (slime.getHealth() <= 0) {
             cout << slime.getName() << " telah dikalahkan!" << endl;
             break;
         }
 
         cout << "\n--- Giliran Slime ---" << endl;
         slime.turn(fighter);
 
         if (fighter.getHealth() <= 0) {
             cout << fighter.getName() << " telah dikalahkan!" << endl;
             break;
         }
 
         // Menampilkan status setelah setiap giliran
         cout << "\n-- Status Setelah Giliran --" << endl;
         cout << fighter.getName() << " HP=" << fighter.getHealth() << " Mana=" << fighter.getCurrMana() << endl;
         cout << slime.getName() << " HP=" << slime.getHealth() << " Mana=" << slime.getCurrMana() << endl;
     }
 
     cout << "\n-- Pertarungan Selesai --" << endl;
     if (fighter.getHealth() > 0) {
         cout << fighter.getName() << " memenangkan pertarungan!" << endl;
     } else {
         cout << slime.getName() << " memenangkan pertarungan!" << endl;
     }
 
     return 0;
 }
>>>>>>> eb11801580a162697ffaca35e9031421c83b0d24
