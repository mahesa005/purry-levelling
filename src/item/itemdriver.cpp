#include <iostream>
#include <vector>
#include <memory>
#include "../include/item/weapon.hpp"
#include "../include/item/armor.hpp"
#include "../include/item/potion.hpp"
#include "../include/item/pendant.hpp"
#include "../include/unit/Unit.hpp"
#include "../include/effect/Effect.hpp"

int main()
{
   // Buat Unit dummy
   std::string unitName1 = "Hero";
   Unit hero(
       unitName1, // name
       1000,      // health
       10,        // level
       1000,      // max_health
       50,        // health regen
       500,       // current mana
       500,       // max mana
       30,        // mana regen
       100,       // base atk damage
       20,        // strength
       15,        // agility
       10         // intelligence
   );

   std::string unitName2 = "Monster";
   Unit monster(
       unitName2,
       800,
       8,
       800,
       30,
       200,
       200,
       10,
       70,
       10,
       10,
       5);

   // Cetak kondisi awal
   std::cout << "=== Kondisi Awal ===\n";
   std::cout << hero.getName() << ": HP=" << hero.getHealth() << " ATK=" << hero.getAtkDmg() << " DEF=" << hero.getDefense() << "\n";
   std::cout << monster.getName() << ": HP=" << monster.getHealth() << " ATK=" << monster.getAtkDmg() << " DEF=" << monster.getDefense() << "\n\n";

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
   std::cout << "=== Equip Item ke Hero ===\n";
   excalibur.display();
   excalibur.useItem(hero);

   dragonArmor.display();
   dragonArmor.useItem(hero);

   phoenixPendant.display();
   phoenixPendant.useItem(hero);