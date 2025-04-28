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
using namespace std;

int main()
{
    // using std::cout;
    // using std::endl;

    // Effect *someEffect = other.effect->clone();
    // std::cout << "Cloning effect: " << typeid(*other.effect).name() << std::endl; // Untuk debug
    // target.addActiveEffect(someEffect);

    // 1) Buat semua karakter
    // std::cout << "Starting the game...\n";

    Fighter fighter("SiPetarung");
    std::cout << "Fighter created: " << fighter.getName() << "\n";

    Mage mage("SiPenyihir");
    std::cout << "Mage created: " << mage.getName() << "\n";
    Assassin assassin("SiPembunuh");
    Berserker berserker("SiPengamuk");
    Necromancer necro("SiNecro");

    // 2) Tampilkan skill unik pertama masing‐masing
    cout << "-- Skill Unik Setiap Karakter --\n";
    cout << fighter.getName() << ": " << fighter.getSkills().front().getName() << "\n";
    cout << mage.getName() << ": " << mage.getSkills().front().getName() << "\n";
    // cout << assassin.getName() << ": " << assassin.getSkills().front().getName() << "\n";
    cout << berserker.getName() << ": " << berserker.getSkills().front().getName() << "\n";
    cout << necro.getName() << ": " << necro.getSkills().front().getName() << "\n\n";

    // 3) Cetak status awal (HP / Mana)
    cout << "-- Status Awal --\n";
    cout << fighter.getName() << " HP=" << fighter.getHealth() << " Mana=" << fighter.getCurrMana() << "\n";
    cout << mage.getName() << " HP=" << mage.getHealth() << " Mana=" << mage.getCurrMana() << "\n";
    cout << assassin.getName() << " HP=" << assassin.getHealth() << " Mana=" << assassin.getCurrMana() << "\n";
    cout << berserker.getName() << " HP=" << berserker.getHealth() << " Mana=" << berserker.getCurrMana() << "\n";
    cout << necro.getName() << " HP=" << necro.getHealth() << " Mana=" << necro.getCurrMana() << "\n\n";

    // 4) Masing‐masing pakai skill ke target contoh
    cout << "-- Menggunakan Skill --\n";

    // Fighter “Second Wind” heal -> target diri sendiri
    fighter.useSkill(&fighter.getSkills().front(), fighter);
    cout << fighter.getName()
         << " HP=" << fighter.getHealth()
         << " Mana=" << fighter.getCurrMana() << "\n\n";

    // Mage “Fireball” -> target Assassin
    mage.useSkill(&mage.getSkills().front(), assassin);
    cout << assassin.getName()
         << " HP=" << assassin.getHealth()
         << " | " << mage.getName()
         << " Mana=" << mage.getCurrMana() << "\n\n";

    // Assassin “Sneaky Stab” -> target Berserker
    // assassin.useSkill(&assassin.getSkills().front(), berserker);
    // cout << berserker.getName()
    //      << " HP=" << berserker.getHealth()
    //      << " | " << assassin.getName()
    //      << " Mana=" << assassin.getCurrMana() << "\n\n";

    // Berserker “Berserker Rage” -> target Necromancer
    berserker.useSkill(&berserker.getSkills().front(), necro);
    cout << necro.getName()
         << " HP=" << necro.getHealth()
         << " | " << berserker.getName()
         << " Mana=" << berserker.getCurrMana() << "\n\n";

    // Necromancer “Life Steal” -> target Fighter
    necro.useSkill(&necro.getSkills().front(), fighter);
    cout << fighter.getName()
         << " HP=" << fighter.getHealth()
         << " | " << necro.getName()
         << " Mana=" << necro.getCurrMana() << "\n\n";

    // 5) Tes summon minion: pakai attack berulang‐ulang sampai minion keluar
    cout << "-- Uji Coba Summon Minion (Necromancer) --\n";
    for (int i = 0; i < 3; i++)
    {
        necro.attack(fighter);
        cout << fighter.getName()
             << " HP=" << fighter.getHealth() << "\n";
    }
    // // Jika minion muncul, kita asumsikan minion menyerang otomatis pada attack berikutnya

    return 0;
}