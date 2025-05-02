#ifndef ITEM_HPP
#define ITEM_HPP

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <string_view>
#include "../include/effect/Effect.hpp"
#include "../include/unit/Unit.hpp"
#include "../include/effect/Effect.hpp"

/*Implemen Item :

1.weapon
2.armor
3.potion
4.pendant
*/
enum class ItemType
{
   Weapon,
   Armor,
   Potion,
   Pendant
};

/*item Rarity:
1.Common (E)
2. Uncommon (D)
3. Rare (C)
4. Epic (B)
5. Legendary (A)
6. Mythic (S)
*/

enum class Rarity
{
   Common,    // E
   Uncommon,  // D
   Rare,      // C
   Epic,      // B
   Legendary, // A
   Mythic     // S
};

enum class EffectType
{
   Offensive,
   Defensive,
   Utility
};

// convert enum ke string_view
std::string_view toString(ItemType type) noexcept;
std::string_view toString(Rarity rarity) noexcept;
std::string_view toString(EffectType effects) noexcept;

class Item
{
protected:
   std::string itemID;
   std::string itemName;
   std::string itemType;
   std::string rarity;
   double baseStat;
   bool isConsumable;
   int damage;
   int defense;
   // vector effect
   std::vector<Effect *> effects;

public:
   // construct Item
   // #<Item ID> <Item Name> <Item Type> <Rarity> <BaseStat> <Effect 1> <Effect 2> <Effect 3>
   // EXC Excalibur Weapon S 500 Critical_Strike -
   // DRA Dragon_Armor Armor A 200 Damage_Reduction Reflect -
   // MNP Mana_Potion Potion C 0 Mana_Regeneration -
   // PHP Phoenix_Pendant Pendant B 0 Health_Regeneration -
   Item(std::string itemID, std::string itemName, std::string itemType, std::string rarity, double baseStat, bool isConsumable);
   virtual ~Item() = default;

   // Inisialisasi efek berdasarkan rarity
   std::string getItemID() const { return itemID; }
   std::string getItemName() const { return itemName; }
   std::string getType() const { return itemType; }
   std::string getRarity() const { return rarity; }
   bool getIsConsumable() const noexcept { return isConsumable; }
   int getBaseStat() const noexcept { return baseStat; }
   int getDamage() const;
   int getDefense() const;
   double getBuyPrice(double basePrice) const;
   double getSellPrice(double basePrice) const;

   const std::vector<Effect *> &getEffects() const { return effects; }

   virtual void initializeEffects(const std::vector<std::string> &inputEffects);
   // virtual void applyEffects(Unit &unit) const;
   // virtual void removeEffects(Unit &unit) const;

   virtual void display() const = 0;
   virtual void useItem(Unit &unit) = 0;
   virtual double getScaledStat() const = 0;
};
#endif
//    // Buat item berdasarkan tipe
//    static std::unique_ptr<Item> createItem(const std::string &itemID, const std::string &itemName,
//                                            const std::string &itemType, const std::string &rarity, int statValue,
//                                            const std::vector<std::string> &effectNames);
// };

// Damage
// Level factor = 1 + (AttackerLevel - TargetLevel) * 0.05

// Damage = [(BaseDamage + WeaponDamage) * (1 + BuffMultiplier
// + EffectMultiplier)] * CriticalMultiplier * RageMultiplier * LevelFactor%

// FinalDamage = Damage * (1 - TargetDamageReduction)

// BaseDamge = %ability * attackvirtual double getScaledStat() const = 0