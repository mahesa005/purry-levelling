#include "../../include/item/Item.hpp"
#include "../../include/item/Armor.hpp"
#include "../../include/item/Weapon.hpp"
#include "../../include/item/Potion.hpp"
#include "../../include/item/Pendant.hpp"
#include "../include/effect/Effect.hpp"
#include <iostream>
#include <stdexcept>
#include <string>
#include <algorithm>

std::string_view toString(ItemType type) noexcept
{
   switch (type)
   {
   case ItemType::Weapon:
      return "Weapon";
   case ItemType::Armor:
      return "Armor";
   case ItemType::Potion:
      return "Potion";
   case ItemType::Pendant:
      return "Pendant";
   }
}

std::string_view toString(Rarity rarity) noexcept
{
   switch (rarity)
   {
   case Rarity::Common:
      return "E";
   case Rarity::Uncommon:
      return "D";
   case Rarity::Rare:
      return "C";
   case Rarity::Epic:
      return "B";
   case Rarity::Legendary:
      return "A";
   case Rarity::Mythic:
      return "S";
   }
}

std::string_view toString(EffectType effect) noexcept
{
   switch (effect)
   {
   case EffectType::Offensive:
      return "Offensive";
   case EffectType::Defensive:
      return "Defensive";
   case EffectType::Utility:
      return "Utility";
   default:
      return "Unknown";
   }
}

Item::Item(std::string itemID, std::string itemName, std::string itemType, std::string rarity, double baseStat, bool isConsumable, std::vector<Effect *> effects) : itemID(std::move(itemID)),
                                                                                                                                                                    itemName(std::move(itemName)),
                                                                                                                                                                    itemType(std::move(itemType)),
                                                                                                                                                                    rarity(std::move(rarity)),
                                                                                                                                                                    baseStat(baseStat),
                                                                                                                                                                    isConsumable(isConsumable), effects(effects)
{
}

Item::~Item()
{
}
int Item::getDamage() const
{
   return damage;
}
int Item::getDefense() const
{
   return defense;
}

std::vector<Effect *> &Item::getEffects()
{
   return effects;
}

// std::unique_ptr<Item> Item::clone() const
// {
//    // Kamu bisa ubah ini jadi pure virtual kalau memang class Item abstract
//    throw std::runtime_error("clone() not implemented in base Item");
// }

void Item::useItem(Unit &target, Unit &unit)
{
   for (auto effect : getEffects())
   {
      if (effect)
      {
         effect->apply(target, unit);
      }
   }
}
void Item::unuseItem(Unit &unit, Unit &target)
{
   for (auto effect : getEffects())
   {
      if (effect)
         effect->remove(unit, unit);
   }
}

bool Item::operator==(const Item &other) const
{
   return (itemID == other.itemID) && (itemName == other.itemName);
}