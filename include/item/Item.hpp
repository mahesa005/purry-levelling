/*Implemen Item :

1.weapon
2.armor
3.potion
4.pendant
*/

/*item Rarity:

1.Common (E)
2. Uncommon (D)
3. Rare (C)
4. Epic (B)
5. Legendary (A)
6. Mythic (S)
*/
/*
#<Item ID> <Item Name> <Item Type> <Rarity> <Base Atk> <Effect 1> <Effect 2> <Effect 3>
EXC Excalibur Weapon S 500 Critical_Strike -
DRA Dragon_Armor Armor A 200 Damage_Reduction Reflect -
MNP Mana_Potion Potion C 0 Mana_Regeneration -
PHP Phoenix_Pendant Pendant B 0 Health_Regeneration -
Keterangan: ItemID adalah campuran huruf atau angka yang panjangnya tiga huruf.
*/
#include <iostream>

class Item
{
private:
   int base_attack;
   std::string itemID;
   std::string itemName;
   std::string itemType;
   std::string rarity;

public:
   Item();
   Item(const std::string &itemID, const std::string &itemName, const std::string &itemType, const std::string &rarity, double baseAttack);
   ~Item();

   std::string getItemID() const;
   std::string getItemName() const;
   std::string getType() const;
   std::string getRarity() const;
   void useItem();
   double getBuyPrice() const;
   double getSellPrice() const;
};