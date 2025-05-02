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

Item::Item(std::string itemID, std::string itemName, std::string itemType, std::string rarity, double baseStat, bool isConsumable) : itemID(std::move(itemID)),
                                                                                                                                     itemName(std::move(itemName)),
                                                                                                                                     itemType(std::move(itemType)),
                                                                                                                                     rarity(std::move(rarity)),
                                                                                                                                     baseStat(baseStat),
                                                                                                                                     isConsumable(isConsumable)
{
}

double Item::getBuyPrice(double basePrice) const
{
   if (rarity == "S")
      return basePrice * 50;
   if (rarity == "A")
      return basePrice * 20;
   if (rarity == "B")
      return basePrice * 10;
   if (rarity == "C")
      return basePrice * 5;
   if (rarity == "D")
      return basePrice * 2;
   if (rarity == "E")
      return basePrice * 1;
   return basePrice;
}

double Item::getSellPrice(double basePrice) const
{
   return this->getBuyPrice(basePrice) * 0.7;
}

int Item::getDamage() const
{
   return damage;
}
int Item::getDefense() const
{
   return defense;
}

void Item::initializeEffects(const std::vector<std::string> &inputEffects)
{
   for (const auto &effName : inputEffects)
   {
      if (effName != "-")
      {
      }
   }
}
