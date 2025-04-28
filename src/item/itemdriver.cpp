// // Driver.cpp
// #include <iostream>
// #include <vector>
// #include <string>

// #include "../include/skill/Skill.hpp"
// #include "../include/unit/Unit.hpp"
// #include "../include/unit/character/Character.hpp"
// #include "../include/unit/character/Mage.hpp"
// #include "../include/unit/character/Assassin.hpp"
// #include "../include/unit/character/Berserker.hpp"
// #include "../include/unit/character/Necromancer.hpp"
// #include "../include/unit/character/Minion.hpp"
// #include "../include/unit/character/Fighter.hpp"
// #include <memory>
// #include "../include/item/weapon.hpp"
// #include "../include/item/armor.hpp"
// #include "../include/item/potion.hpp"
// #include "../include/item/pendant.hpp"
// #include "../include/unit/Unit.hpp"
// #include "../include/effect/Effect.hpp"
// #include "../include/unit/character/Assassin.hpp"
// using namespace std;

// int main()
// {
//    Assassin assassin("Shadow");

//    // Cetak kondisi awal
//    std::cout
//        << "=== Kondisi Awal ===\n";
//    std::cout << assassin.getName() << ": HP=" << assassin.getHealth() << " ATK=" << assassin.getAtkDmg() << " DEF=" << assassin.getDefense() << "\n";

//    // Buat item
//    std::vector<std::string> weaponEffects = {"Critical_Strike"};
//    Weapon excalibur("EXC", "Excalibur", "S", 500, weaponEffects);

//    std::vector<std::string> armorEffects = {"Damage_Reduction", "Reflect"};
//    Armor dragonArmor("DRA", "Dragon Armor", "A", 200, armorEffects);

//    std::vector<std::string> potionEffects = {"Health_Regeneration"};
//    Potion manaPotion("MNP", "Mana Potion", "C", 0, potionEffects);

//    std::vector<std::string> pendantEffects = {"Health_Regeneration"};
//    Pendant phoenixPendant("PHP", "Phoenix Pendant", "B", 0, pendantEffects);

//    // Gunakan item ke hero
//    std::cout << "=== Equip Item ===\n";
//    excalibur.display();
//    excalibur.useItem(assassin);
//    excalibur.getItemID();
//    excalibur.getItemName();
//    excalibur.getType();
//    excalibur.getRarity();

//    dragonArmor.display();
//    dragonArmor.useItem(assassin);

//    phoenixPendant.display();
//    phoenixPendant.useItem(assassin);

//    std::cout << "\nSetelah equip:\n";
//    std::cout << assassin.getName() << ": HP=" << assassin.getHealth() << " ATK=" << assassin.getAtkDmg() << " DEF=" << assassin.getDefense() << "\n\n";
// }