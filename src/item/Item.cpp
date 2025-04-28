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

Item::Item(std::string itemID, std::string itemName, std::string itemType, std::string rarity, double baseAttack, bool isConsumable) : itemID(std::move(itemID)),
                                                                                                                                       itemName(std::move(itemName)),
                                                                                                                                       itemType(std::move(itemType)),
                                                                                                                                       rarity(std::move(rarity)),
                                                                                                                                       baseAttack(baseAttack),
                                                                                                                                       damage(damage),
                                                                                                                                       defense(defense), isConsumable(isConsumable)
{
}

double Item::getBuyPrice() const
{
   double basePrice;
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

double Item::getSellPrice() const
{
   return getBuyPrice() * 0.7;
}

int Item::getDamage() const
{
   return damage;
}
int Item::getDefense() const noexcept
{
   return defense;
}

std::unique_ptr<Item> Item::createItem(const std::string &itemID, const std::string &itemName,
                                       const std::string &itemType, const std::string &rarity,
                                       const std::string &armorType, int statValue,
                                       const std::vector<std::string> &effectNames)
{
   if (itemID.length() != 3 || !std::all_of(itemID.begin(), itemID.end(), [](char c)
                                            { return c >= 'A' && c <= 'Z'; }))
   {
      throw std::invalid_argument("ItemID harus 3 huruf besar (A-Z)!");
   }
   std::unique_ptr<Item> item;
   if (itemType == "Weapon")
   {
      item = std::make_unique<Weapon>(itemID, itemName, itemType, rarity, statValue, effectNames);
   }
   else if (itemType == "Armor")
   {
      item = std::make_unique<Armor>(itemID, itemName, itemType, rarity, armorType, statValue);
   }
   else if (itemType == "Potion")
   {
      item = std::make_unique<Potion>(itemID, itemName, itemType, rarity, statValue, effectNames);
   }
   else if (itemType == "Pendant")
   {
      item = std::make_unique<Pendant>(itemID, itemName, itemType, rarity, statValue, effectNames);
   }
   else
   {
      throw std::invalid_argument("Tipe item tidak valid: " + itemType);
   }
   return item;
}