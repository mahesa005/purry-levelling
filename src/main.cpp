// Driver.cpp
#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <chrono>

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
#include "../include/dungeon/Chamber.hpp"
#include "../include/dungeon/Dungeon.hpp"
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"
#define BOLD "\033[1m"
#define UNDERLINE "\033[4m"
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

int main()
{
    //  // Membuat karakter dan mob
    //  Fighter fighter("SiPetarung");
    //  Slime slime(5);

    //  cout << "-- Pertarungan Dimulai --" << endl;
    //  cout << fighter.getName() << " vs " << slime.getName() << endl;

    //  // Loop pertarungan
    //  while (fighter.getHealth() > 0 && slime.getHealth() > 0) {
    //      cout << "\n--- Giliran Fighter ---" << endl;
    //      if (fighter.getCurrMana() >= fighter.getSkills().front().getManaCost()) {
    //          fighter.useSkill(&fighter.getSkills().front(), slime);

    //      } else {
    //          fighter.attack(slime);
    //      }

    //      if (slime.getHealth() <= 0) {
    //          cout << slime.getName() << " telah dikalahkan!" << endl;
    //          break;
    //      }

    //      cout << "\n--- Giliran Slime ---" << endl;
    //      slime.turn(fighter);

    //      if (fighter.getHealth() <= 0) {
    //          cout << fighter.getName() << " telah dikalahkan!" << endl;
    //          break;
    //      }

    //      // Menampilkan status setelah setiap giliran
    //      cout << "\n-- Status Setelah Giliran --" << endl;
    //      cout << fighter.getName() << " HP=" << fighter.getHealth() << " Mana=" << fighter.getCurrMana() << endl;
    //      cout << slime.getName() << " HP=" << slime.getHealth() << " Mana=" << slime.getCurrMana() << endl;
    //  }

    //  cout << "\n-- Pertarungan Selesai --" << endl;
    //  if (fighter.getHealth() > 0) {
    //      cout << fighter.getName() << " memenangkan pertarungan!" << endl;
    //  } else {
    //      cout << slime.getName() << " memenangkan pertarungan!" << endl;
    //  }
    Fighter fighter("SiPetarung");
    // Slime slime(5);
    // slime.useSkill(&slime.getSkills().front(), fighter);
    // cout<< " ========================" << endl;
    // for (int i = 0; i < fighter.getActiveEffects().size(); i++)
    // {
    //     fighter.getActiveEffects()[i]->displayEffect();
    // }

    // cout<< " ========================" << endl;
    // fighter.getActiveEffects()[0]->apply(fighter, slime);
    // for (int i = 0; i < fighter.getActiveEffects().size(); i++)
    // {
    //     fighter.getActiveEffects()[i]->displayEffect();
    // }

    // cout<< " ========================" << endl;
    // fighter.getActiveEffects()[0]->apply(fighter, slime);
    // for (int i = 0; i < fighter.getActiveEffects().size(); i++)
    // {
    //     fighter.getActiveEffects()[i]->displayEffect();
    // }
    // cout<< " ========================" << endl;
    // fighter.getActiveEffects()[0]->remove(fighter);
    // for (int i = 0; i < fighter.getActiveEffects().size(); i++)
    // {
    //     fighter.getActiveEffects()[i]->displayEffect();
    // }
    cout << RED << R"(
⠠⢀⠀⠄⡀⠠⠀⠄⠠⠀⠄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠀⠀⠀⠀⠀
⠀⠂⡐⢀⠂⠐⡀⠂⠌⡐⠠⢈⠐⠠⠁⠈⠀⠁⠀⠀⠀⠀⠀⡀⠀⢠⠀⡄⠠⢀⠂⠄⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠀⠀⠀⠀⠀⠀⠀⠀⠐⡀⠂⠄⠠⢀⠀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠠⠈⢀⠐⠀
⠈⠐⠄⠂⠌⠐⠠⢁⠂⠄⠀⠀⠀⠀⠀⠀⠀⢀⠀⠄⡂⢌⠰⢀⠁⢲⠈⢄⡑⠢⠈⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠂⠈⠄⡀⠀⠀⠀⠀⠀⠀⠰⠁⠌⡐⢀⠃⠄⡁⢂⠐⡀⢀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
⢀⠂⠰⢈⠀⠂⠄⠀⠀⠀⠀⠀⠀⠀⠠⠄⡉⢄⠊⡔⢁⠂⢆⠡⠊⠐⡌⠢⠐⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⡀⢒⠈⡡⢂⠄⡀⠀⠀⠠⢉⠔⡐⢂⠀⢒⠀⢂⡐⢀⠂⠌⡐⠠⠀⠄⠀⠀⠀⠀⠀⠀⠀⠀⠁
⠀⠌⡐⠀⠈⠀⠀⠀⠀⠀⠀⡄⢂⠩⠐⡌⠰⡈⠔⡈⢆⡉⢢⢁⠃⠀⠀⠀⠀⠀⠀⠀⠀⠠⠈⠀⠀⠀⠀⠀⢠⢂⡑⠢⡑⢄⠣⠰⡐⡀⠀⠀⠂⠀⠐⠀⠀⢌⡘⠠⠐⡂⠌⡐⠠⠁⠌⠠⢁⠂⠄⠀⠀⠀⠀⠀⠀
⠈⠀⠀⠀⠀⠀⠀⢀⠀⢆⠱⢀⠎⡐⠡⢌⡑⢌⠢⡑⢢⠘⡄⠂⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡀⢤⠐⠲⡘⢆⠆⡬⢑⡌⠦⣑⠣⣘⢡⠀⠀⠀⠀⠀⠀⠀⠀⠈⠅⡃⢌⠰⣀⠃⠩⡀⠅⠂⠌⡐⢀⠂⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠐⢂⡘⢄⠊⡔⢂⠡⠃⠆⡘⡄⠣⠜⡀⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⢀⠆⡓⠌⡆⣉⢣⠙⣌⠚⡤⢣⠜⡢⢅⡚⢤⠃⠀⡠⢆⡄⡀⠀⠀⠀⠀⠀⠈⠀⠣⢀⠠⡑⢈⠤⢉⡐⠈⠄⠂⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠉⡄⠢⢌⠒⡈⢆⡑⢂⠦⠁⠘⠁⠀⠀⠀⠀⣠⢀⡔⢢⡙⠰⢂⠑⠈⢎⡸⢤⡙⢰⡡⢎⡱⢎⡜⣡⠓⣌⠳⡬⠜⠂⠀⠈⠵⣊⠴⡙⢆⣄⠀⠀⠀⠀⠀⠀⠀⠂⠅⣂⠒⡄⠄⡃⠌⠂⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠐⡌⢑⠢⡑⢌⠢⠘⠀⠀⠀⠀⠀⠀⢀⢠⡞⡡⢎⡐⡡⠈⠁⠀⠀⠀⠀⠑⢦⡙⢦⡙⢦⡍⢿⣘⠦⡹⢌⠧⠑⠀⠀⠀⠀⠀⠀⠙⡜⢦⣚⣯⠱⣂⡀⠀⠀⠀⠀⠀⠀⠑⣈⠒⢌⠰⠁⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠐⢌⠢⡑⠈⠀⠀⠀⠀⠀⠀⠀⠀⣠⠲⢃⠬⡑⠦⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⢇⡳⣌⠳⡼⠹⠜⣪⠕⣮⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠑⠪⢛⢧⠣⡝⢦⡄⠀⠀⠀⠀⠀⠀⠈⠂⠆⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⢊⠐⠀⠀⠀⠀⠀⠀⠀⣀⢒⡱⢆⠏⠀⠚⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠳⣬⢳⡩⢇⠀⣷⢪⡅⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠛⢶⣙⠶⣘⢫⢤⡀⠀⠀⠀⠀⠈⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡀⣄⡳⡜⢎⡱⠊⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢿⣿⣿⡞⣬⠃⠀⠀⠀⠀⢀⠀⠀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠹⢌⡳⢦⡙⡤⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⠲⡑⢣⠒⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡠⠄⠀⠀⠀⠀⠀⠀⠀⠀⠈⠿⡇⡚⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⢀⠀⠀⠀⠀⠈⠒⢭⡱⢎⠶⣀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⢀⡰⢡⠛⠁⠘⠀⠀⠀⠀⠀⠀⠀⠀⡀⢖⡒⢦⠲⡙⠊⠁⠀⠀⠀⠀⠀⠀⣀⢀⢀⠀⠀⠈⠀⣀⣀⠀⡀⠀⠀⠀⠀⠀⠐⠀⠀⠀⠸⠱⠎⡝⠲⣄⠀⠀⠀⠀⠈⠙⠮⣑⢫⡄⡀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⡜⠤⡒⠅⠀⠀⠀⠀⣀⠀⠀⠀⠀⡀⠒⡹⢬⡙⢦⠱⠄⠀⣀⣠⣤⡤⠒⠒⠉⠉⠀⠈⠙⢷⣖⣾⣟⣻⡟⠉⠿⠖⠂⠒⠐⠢⠤⣤⣀⡀⠀⠂⡀⠡⣈⠦⠀⠀⠄⡀⠀⠀⠈⠲⣘⠵⣂⡀⠀⠀
⠀⠀⠀⠀⢀⠰⣉⠔⡣⠉⠀⠀⠀⠀⡰⠁⠀⠀⠀⢀⡠⢎⡑⢊⡥⣄⠒⠊⠉⠉⠁⠀⠀⠀⠀⠀⠀⠀⣿⣿⣾⣟⣿⣾⣿⡁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠉⠓⢤⡠⢄⠀⡟⡄⠀⠀⠑⡄⠀⠀⠀⠀⠑⢣⡒⡤⡀
⠀⠀⠀⢠⢌⠲⢡⠎⠀⠀⠀⢀⡀⠰⠁⠀⢀⡰⢜⣡⢛⡦⠝⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡈⠹⢿⣯⣷⠟⠉⣁⠀⠀⠀⠀⡀⠀⠄⠠⠀⠀⠀⠀⠀⠉⠛⢦⠙⠸⣅⠀⠀⠈⢇⠀⠀⠀⠀⠀⠙⠴⣙
⠀⠀⣄⠣⢊⠲⠁⠀⠀⠀⠀⣼⢂⠁⠀⡰⢪⡴⠋⠄⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠄⡀⠀⠀⠀⠀⠀⠹⣦⣈⢛⣠⣴⠾⠃⠀⠀⠀⠄⡀⠂⠄⠂⠀⠐⠀⠀⡀⠀⠀⠈⢣⠀⠘⣆⠀⠀⠘⡀⢠⠀⠀⠀⠀⠀⠑
⠀⠒⡌⣅⠋⠀⠀⠀⠀⠀⢸⡼⠀⠀⢠⡟⠁⠀⠀⠀⠀⠀⠀⢀⠀⠀⠀⠀⠀⠀⠀⠀⠄⠀⡁⠠⠀⠀⢀⠈⠹⣿⣟⣧⡀⠀⠀⠀⠐⠠⠐⠄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⣄⠷⡀⠀⠀⠀⢢⢃⠀⠀⠀⠀⠀
⠀⡡⠒⠬⠀⠀⠀⠀⠀⠀⢧⡟⠀⠀⡎⢁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠂⠀⠄⠀⢀⣤⣄⣳⣶⣿⣏⠉⡆⠀⠀⠀⠁⠀⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢞⡅⠀⠀⠀⡏⡬⠀⠀⠀⠀⠀
⠀⢱⢈⠀⠀⠀⠀⠀⠀⢈⡷⣫⠀⠠⡇⠊⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣤⣄⠀⠀⠀⠀⠀⠀⠀⠀⢀⣿⠀⠹⣿⣿⢿⡿⣠⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣶⠆⠀⠀⠀⠀⠀⠀⠀⢸⠄⠀⠀⠀⣇⠳⡅⠀⠀⠀⠀
⠀⢠⠋⠄⠀⠀⠀⠀⠀⣹⢼⡇⠀⠐⡧⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠳⠋⠀⠀⠀⠀⠀⠀⠀⠀⣹⣿⣄⣀⣿⣟⠏⣿⣿⣿⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡞⠀⠰⠀⠀⢸⡏⡼⠀⠀⠀⠀
⠀⠠⢍⠀⠀⠀⠀⠀⢰⢯⣯⠆⠀⢘⡧⠀⠀⢀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣴⣿⣿⣿⣟⠯⣿⣿⣿⣯⣿⣿⡄⠀⠐⠢⣀⠀⠀⠀⠈⠀⠀⠀⠀⠀⠀⠀⠀⠐⠀⠠⢸⡇⠀⠐⣯⢳⡄⠀⠀⠀
⠀⠀⢌⡀⠀⠀⠀⠀⣸⢿⣼⡁⠀⣈⠀⠁⠀⠀⠈⠐⠒⠂⠀⠤⠶⠄⠀⣀⣄⣠⣴⠞⠁⠠⠚⣹⣿⣟⣾⣿⠄⠀⠉⢿⣿⣿⣽⣿⣶⣀⠀⠨⣟⠛⠓⠲⠶⠆⠀⠀⠀⠀⠀⠀⣀⣤⣴⡿⡇⠀⠀⢾⣳⢆⠀⠐⠀
⠀⠀⠀⡒⠀⠀⠀⠀⣾⣿⢿⠀⠀⣽⣷⣶⣷⣶⣤⣄⠀⠀⠀⠀⢀⣠⣶⣿⡿⠟⠉⠀⣀⣴⣾⣿⣿⠛⢻⣿⠀⠀⠄⠈⢿⣿⣿⣽⣿⣿⣶⣄⡈⠑⢦⣄⠀⠀⠀⠀⢀⣴⣶⣿⡿⣟⣯⣿⡇⠀⠀⠘⣧⢯⠀⠈⠆
⠀⠀⠀⠀⠀⠀⠀⢸⣿⡿⣟⠀⠀⣿⣿⣙⣿⡿⣟⢋⣸⣿⣿⣿⣿⣿⡿⠟⠁⣠⣴⣿⣿⡿⠿⠛⠁⣠⣾⠏⠀⠐⢀⣶⣿⣿⠼⣟⣯⣿⣿⣿⣿⣶⣄⠈⠻⣿⣿⣿⡀⠙⣿⣯⣿⢿⣻⣽⡧⠀⠀⠀⣿⡽⡂⠀⢣
⠀⠀⢈⠀⠀⠀⢀⣿⡿⣿⠇⠀⠀⢿⣿⣻⣯⣿⢋⣾⣿⡿⣿⡿⠟⠉⣀⣴⣾⣿⣿⢿⠓⣉⡠⠔⢰⣿⡟⠀⣾⣾⣿⠛⠻⣟⣿⠿⢷⡿⠯⢿⣿⣽⣿⣿⣦⣤⣙⣿⣿⣄⠘⠛⠻⢿⣟⣯⣷⠀⠀⠐⣿⣞⡥⠀⢸
⠀⢀⠂⠀⠀⠀⢸⣿⣟⣿⠀⠀⠀⢸⣿⣿⣿⠏⠿⠟⠛⠋⠁⣀⣴⣾⣿⣿⣿⢿⠿⠋⢉⣀⣤⣾⣿⡿⠀⠀⢸⣿⣿⠀⠀⠻⠛⣿⣿⣿⣿⣶⣶⣽⣿⣿⡿⣟⣿⣽⣿⣻⡆⠈⢦⣀⠈⠉⢿⠀⠀⣬⣷⢾⡗⠀⢨
⠀⢂⠀⠀⠀⠀⣿⣿⢯⡟⠀⡆⠀⢸⣯⡃⠀⠀⣠⣴⣶⣾⣿⣿⡿⣿⣿⣯⣿⣿⣾⣿⣿⣿⣿⣿⣮⣷⣾⣶⣤⣉⣽⣶⣦⣶⣾⣿⣿⣯⣿⡿⣿⡿⣿⣾⣿⡍⠛⢿⣾⣿⣿⡆⠈⢿⣿⣄⠀⠀⢰⣞⣿⣯⢿⡀⠀
⠠⠁⠀⡀⠀⢸⣿⣯⣿⠃⢠⠃⠀⠙⠘⠁⣠⣾⣿⠿⣿⡿⠏⠓⣿⣿⣷⣿⣿⣽⣿⣯⣿⣿⣾⢿⣟⣿⡿⣿⣿⣿⣿⢿⣿⣿⣿⣿⣷⣿⣻⣿⣟⣿⣿⣽⣿⣿⣶⡌⠙⢷⣿⣥⡄⠀⠉⠸⣆⠀⠸⣏⣿⣾⣻⡄⠀
⠄⠁⠐⢀⣰⢿⣿⡿⠃⢀⣦⠀⠀⣼⡿⠃⢀⣠⡾⠛⠁⣀⣴⣾⣿⣟⣯⣿⣟⣯⣿⣿⣿⣿⠿⠛⠛⠋⠿⠟⠷⠿⠛⠛⠋⠋⠈⠀⠉⠙⠻⠿⣿⣿⣽⣿⣳⣿⢿⣦⡀⠠⠙⠻⢷⡄⠀⣀⠸⠆⠀⠫⣿⡷⣏⡷⡀
⠊⠀⡘⣤⣟⢻⡟⠁⢠⣿⣧⠀⢸⡟⠁⣠⡞⠁⣤⣶⠛⢩⣵⣿⣷⣿⣿⣿⣾⣿⣿⠛⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠙⢻⣿⣯⣿⣿⣿⣦⡀⠀⠀⠀⠀⡌⣷⠂⠀⠐⣿⣿⣽⣳⡅
⠀⢠⢃⣼⡏⢚⠁⢀⣾⣿⣿⠀⠘⡇⠀⡇⠀⠀⠉⠀⣰⣾⣿⣿⢿⣻⣿⡿⠟⠋⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠙⠻⠷⣿⣿⣧⠄⠀⠀⠀⠀⠹⠂⠀⢀⡿⣷⢯⣳⢧
⠀⢆⢣⣿⠁⠂⢠⣾⣿⡟⣿⡇⠀⠁⠀⡧⠀⠀⠀⠀⠙⠛⠛⠋⠉⠉⠀⠀⠀⠀⠀⢀⠀⢀⣤⣀⣾⣷⡄⣠⣾⣶⣤⣼⣿⣇⢀⣴⣶⡀⠀⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣬⢿⣯⢻⣧⢻
⡈⢆⡿⠰⠁⣠⣿⣿⣻⣿⢿⣿⡄⠀⠀⠘⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⣤⠀⢰⣿⠀⢸⣧⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⣾⣿⡆⢠⣶⠀⣠⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣟⣯⣟⢷⡺⢧
⡜⣸⠀⢁⣼⣿⣿⣻⣽⣾⣏⣿⣧⠀⠀⠀⠐⡄⠀⠀⠀⠀⠀⠀⢠⠀⣿⣧⣾⣿⢰⣿⠿⣿⡿⠛⢿⣿⡿⢿⣿⠟⠛⠿⠟⠐⢿⣿⣿⢿⣿⣿⣇⢸⣿⢀⣿⠃⠠⠆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣏⣾⡽⢾⡹⢧
⡜⡡⢌⣾⣿⣯⣿⡿⣯⣷⡿⣿⣿⠀⠀⠀⠀⣷⠀⠀⠀⠀⠀⠀⠈⠿⢿⡟⠉⣋⣤⡉⠀⣤⣤⣶⣿⣿⣶⣾⣿⣿⣶⣾⣿⣷⣠⣽⡏⣠⣿⣿⡏⣼⠃⣸⡿⠀⠘⠀⠀⢀⠂⠀⠀⠀⠀⠀⠀⠀⣿⣧⡿⣽⡏⣟⢧
⡘⣡⣾⣿⡷⣿⣽⡿⣿⣳⣿⣿⣻⠀⠀⠀⠀⢻⣆⠀⠀⠀⡀⠀⠀⠀⠀⣶⡈⣿⣿⣿⣦⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠋⣰⠇⣼⣿⡇⠀⠀⠀⣰⠋⠀⠀⠀⠀⠀⠀⠀⠀⣿⢺⣿⠶⣻⣭⣏
⣰⣿⣟⣷⣿⢿⣳⣿⣿⣽⣷⡿⣿⠀⠀⠀⠀⢸⠈⡀⠀⡀⠐⣄⠀⠀⠀⠘⠁⠈⢻⣿⣿⣿⣿⡿⢿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡟⢠⣿⠀⣿⣿⠇⠀⢀⣼⠃⠀⡀⠀⠀⠀⠀⠀⠀⠀⣿⢣⣿⢃⣵⢫⡝
⣿⡷⣿⣻⣾⣿⣟⣯⣷⣿⢾⣿⡿⠀⠀⠀⠀⠀⠀⠰⡀⢳⡄⠘⢷⣄⠀⠀⠀⠉⠀⠻⠟⠙⢿⠃⠈⠿⠃⠹⣿⠏⢹⣿⡿⠙⣿⡟⢸⡿⠀⣾⡟⢰⠿⠁⠀⣠⣿⠁⠀⢠⡇⠀⠀⠀⠀⠀⠀⠀⡏⡘⣧⣻⡞⢍⡻
⣿⡿⣟⣿⡷⣿⣯⣿⣷⡿⣿⣻⠁⠀⠀⠀⠀⠀⠀⠀⢇⠀⣿⡄⢾⣿⣦⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠀⠀⠈⠁⠀⠀⠀⠈⠀⠀⠀⣤⣾⡟⠁⡀⠀⡼⠀⠀⠀⠀⠀⠀⡀⠀⢠⣿⢷⣻⡼⢮⡽
⣿⡿⣟⣯⣿⢿⣽⣷⡿⣿⣿⠃⠀⠀⠀⠀⠀⠀⠀⠀⠘⡀⠸⣷⡀⠻⣿⣿⣶⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣤⣾⣿⣫⣴⡟⠀⡸⠁⠀⠀⠀⠀⠀⠀⢆⠀⢸⣿⣻⢞⣽⢫⣞
⣿⡿⣟⣿⣽⡿⣿⣾⢿⣿⠇⠀⠀⠀⠀⢂⠀⠀⠀⠀⠀⠡⠀⢻⣿⡄⠹⣿⣽⣿⣿⣶⣦⣤⣄⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣀⣠⣠⣴⣿⡿⣿⣾⣿⠏⠀⡘⠀⢠⠀⠀⠀⠀⠀⣘⠂⠀⢸⡿⣽⣻⢮⡗⣞
⣿⡿⣟⣯⣿⣟⣿⣾⡿⣟⠀⡜⠀⠀⠀⢈⢳⡄⠀⠀⠀⠀⠰⠈⢻⣿⣧⠠⢿⣯⣿⣽⡿⣿⢿⣿⣿⣶⣶⣴⣤⣶⣶⣶⣾⣿⣿⡿⣿⣿⠿⠟⢏⣛⣿⡷⡿⠀⡼⠁⠀⠀⠀⠀⠀⠀⠰⣀⢋⠀⢸⣿⣳⢯⣗⣻⡼
⣿⢿⣻⣟⣷⣿⣻⣾⣿⢇⡰⢃⡎⠀⠀⠀⢻⣧⠀⠀⠀⠀⠀⠀⠀⢻⣿⣷⣂⢿⣿⣾⣟⡿⣿⢿⣾⣿⣽⣿⣻⣽⡿⣛⡻⠽⠷⠛⠉⠀⣀⣴⣾⡿⣟⣿⢡⡾⠁⠀⠀⠀⠀⠀⠀⠀⢰⡂⠌⠀⢸⣟⣯⣟⡾⣵⢫
⣿⡿⣟⣯⣿⣾⡽⣷⣿⠠⠑⣺⠄⠀⠀⠀⠨⣿⡆⠀⠀⠀⠀⠀⠀⠀⢻⣿⢿⣎⣿⣯⣿⣿⣷⣶⣤⣦⣤⣤⣀⣄⣀⢀⠀⠀⢀⣠⣴⣿⣿⣟⣯⣿⢿⣿⣿⠁⠀⠀⠀⠀⠀⠀⠀⠀⢢⣟⠠⠀⠈⣿⣟⣾⡽⣎⣿
⣿⣟⣿⣿⣳⣯⣿⢿⡇⠡⣸⠇⡞⠀⢀⠀⠀⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠻⣿⣻⣯⣿⢷⣿⡾⣟⣿⣽⣟⣿⡿⣿⣟⣾⣶⣿⡿⣿⣻⣽⣾⣟⣯⣿⣻⡟⠂⠀⠀⠀⠀⣀⠀⠀⠀⠀⣱⣿⡀⠁⠀⣿⡿⣽⣻⣽⡿
⣿⣯⣿⣾⣟⣧⣿⣿⠇⢰⡏⣞⡡⠀⣼⠀⠀⣿⣿⣧⠀⠀⠀⠀⠀⠀⠀⠀⠙⣿⣽⣿⣻⣷⡿⣿⣯⣿⣻⣯⣿⣟⣿⣯⣿⢾⣿⣟⣿⣯⣿⣾⣿⡷⠋⠀⠀⠀⠀⣀⣴⣿⡆⠀⠀⠀⣼⣿⡥⠀⠀⢺⣿⣻⣯⣿⢳
⣿⡷⣿⣳⣿⢧⣿⣻⣄⡿⡘⢦⡁⠀⣿⡆⠀⣿⣿⣽⣇⠀⠀⠀⠀⠀⠀⠀⠀⠈⠻⣽⣿⣳⣿⣟⣷⡿⣯⣷⡿⣯⣷⡿⣽⣿⣳⣿⣻⣾⣿⡽⠋⠀⠀⠀⠀⠀⣼⣿⡿⣿⠀⠀⠀⠀⣾⢿⣷⡀⠁⢘⣿⣷⣿⣺⣿
⣿⣟⣿⣻⣽⢻⣯⣿⡇⠒⡍⢦⠁⢰⣿⡇⠀⣿⣯⣿⢿⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠙⠻⠷⢿⣯⣿⣟⣷⣿⣟⣷⣿⣿⣽⡿⠷⠟⠋⠁⠀⠀⠀⠀⠀⣤⣿⡿⣿⣽⣷⡇⠀⠀⢠⣿⣿⣻⣆⠡⠀⢿⣾⢳⣿⣻
⣿⡿⣽⣟⣯⢾⣟⣷⣿⠀⠙⣂⠀⢼⣿⡇⠀⣿⣯⣿⢿⣻⣆⠀⠀⢀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠉⠙⠛⠙⠋⠉⠁⠈⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡜⢾⣻⣽⣿⣽⣾⣷⠀⠀⢰⣿⡷⣿⣻⡀⠄⠸⣿⣿⡽⣿
⣿⢿⣻⣽⡷⣿⡿⣯⡏⠘⡄⠀⢀⣾⡿⣷⠀⢹⣷⡿⣿⣻⣿⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣶⡽⣿⡿⣟⣾⣟⣾⣿⠀⠀⣼⣿⣻⣿⣽⣧⠀⠀⣿⣿⠃⡸
⣿⣿⣻⣽⢿⣽⡿⣿⡁⠈⠆⠀⢨⣿⣽⣿⠀⢸⣿⢿⣻⣽⣾⣾⣦⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣟⣾⣿⢿⣻⣾⡿⣽⠂⠀⣿⣿⣽⡷⣟⣿⡄⠀⢸⡏⢀⠷
⣿⣾⢿⣽⡿⣾⢿⡯⢐⡁⠀⠀⣸⣿⣳⣿⡄⠘⣿⣿⣻⡿⣷⣯⢿⣷⡀⠀⠄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⡷⣿⣻⣾⡿⣟⣷⣿⡿⠀⣸⣿⣟⣾⡿⣿⣽⢿⡆⠈⠀⣌⠻
⣿⣽⡿⣯⣿⢻⣿⢧⣙⠂⠀⢀⣿⣿⡽⣟⡇⠀⢹⣿⣽⣿⣻⣽⣟⣯⠷⠀⠀⠀⠀⠀⠀⠠⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢘⣿⣟⣿⣽⣷⡿⣟⣿⣾⡏⢀⣿⡿⣯⣟⣿⣽⣾⡿⣷⡀⠘⣦⣍
⣿⣳⣿⢿⡃⠸⣍⠞⡄⠀⠀⣸⣿⡷⣿⢿⡃⠀⠀⣿⣷⣟⣯⣿⡾⣿⣷⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣯⣿⣻⣾⣟⣿⣻⣾⡇⢠⣿⢿⣻⣽⣯⣿⢷⡿⣟⣧⠀⢿⣿
⣵⣿⣟⠯⣁⠳⡈⠃⢀⠂⢰⣿⣯⣿⣟⣿⠄⠐⠀⣻⣷⢿⣻⣾⣟⣷⡿⣿⣦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣼⣿⣳⣿⢯⣷⡿⣯⣿⢷⡇⣼⡿⣟⣿⣳⣿⣽⣿⣻⢿⣿⡆⠈⢿
⣿⣟⠞⢤⠃⢇⠀⢀⠌⢰⣿⣯⣷⢿⣾⣻⡇⠀⠀⠈⢿⣟⣯⣷⢿⣯⣿⣻⣽⣷⣦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣾⣿⢿⣽⣿⣻⣽⣿⣻⣽⣿⢂⣿⣿⣻⣽⡿⣾⢷⣻⣟⣿⢾⣿⠀⠘
⡟⡁⠎⡬⠙⠀⢀⠠⢒⣼⣿⣳⡿⣯⣷⡿⣷⣄⠀⠀⢸⡿⣯⣿⢯⣷⡿⣽⡷⣯⣿⢿⣶⣄⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢤⣾⡿⣟⣯⣿⣟⣾⢿⣽⡾⣿⣽⣾⢹⣿⢷⣟⣯⣿⣟⣿⣯⣿⢾⣟⣿⣧⠀
⠠⠘⡄⠃⠁⢠⢊⢰⣿⢿⣽⣛⡿⣿⣳⣿⣟⡿⣷⡄⠀⢿⡿⣽⡿⣯⢿⡿⣽⢻⣽⡿⣯⣿⢿⣿⣿⣶⣶⣶⣶⣾⣷⣶⣿⠿⢃⣰⣾⢿⣽⡿⣯⣷⡿⣯⣿⢯⣿⢯⣷⡏⣾⣿⢯⣿⣻⣾⢯⣷⡿⣾⣟⣯⣿⣽⣆
⢢⠑⡌⠀⢠⠃⢦⣿⢯⣿⢯⣿⢿⣽⣭⣳⣿⣻⠿⡿⠄⠈⣿⣿⣽⣟⣿⣻⢿⣇⠹⣿⣽⡾⣟⣷⢿⣞⣯⣿⡽⣷⣻⣽⣯⣳⡿⣿⣽⢿⣯⡿⣟⣷⣿⣻⣽⣟⣯⣿⡟⣰⣿⣟⣿⣽⡷⣿⣻⣽⢿⣯⣿⣽⡾⣯⣿
⠄⠃⠀⢌⠢⣸⣟⣯⣿⢯⣿⢯⣿⢯⣟⣿⢾⣟⣿⣷⡆⠀⠸⣷⡿⣾⢯⣿⣻⢿⡆⢹⣿⣽⢿⣯⣿⣻⣽⡾⣟⣿⡽⣷⣻⡿⣽⡿⣾⣿⠋⣹⣿⣽⡾⣟⣷⡿⣯⣿⢁⣿⣟⣾⣟⣾⢿⣽⡿⣽⣿⣳⡿⣞⣿⣽⣻
⠀⠀⠌⡐⣲⡿⣯⢿⡾⣟⣯⣿⢯⣿⣻⣾⣟⣯⣷⢿⡃⠀⠀⢻⣽⣿⣻⢷⣿⣻⣿⡄⠹⠿⣻⣾⢷⣟⣯⣿⢿⣽⣻⣟⣷⣿⣻⣽⠗⠃⣼⣿⣻⣞⣿⢿⣽⣻⣽⠇⣸⣿⢾⣟⣾⢿⣯⣷⢿⣟⣾⣽⣟⣿⣽⣯⢿
⠀⡈⢰⡱⣯⣽⣫⢿⡽⣯⣛⣾⢿⣽⡷⣿⢾⣻⣾⢿⡷⠀⠀⠈⢻⣾⣟⣿⡾⣟⣾⣿⡀⢆⡁⡉⠛⢯⣿⠾⣟⣯⣷⡿⣽⣾⠟⡁⠌⣲⣿⣳⣿⣻⣾⢿⣽⣟⡯⢰⣿⣻⣯⣿⢯⣿⣳⣿⣯⣿⣽⡾⣟⣾⣷⣻⣿
    )" << RESET
         << endl;
    string dungeonClass = "E";
    Dungeon dungeon(fighter, dungeonClass);
    dungeon.startDungeon();

    return 0;
}