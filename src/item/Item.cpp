#include "../../include/item/Item.hpp"
#include <iostream>
#include <stdexcept>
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
   return "Unknown";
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
   return "Unknown";
}

Item::Item(std::string itemID, std::string itemName, std::string itemType, std::string rarity, double baseAttack) : itemID(std::move(itemID)),
                                                                                                                    itemName(std::move(itemName)),
                                                                                                                    itemType(std::move(itemType)),
                                                                                                                    rarity(std::move(rarity)),
                                                                                                                    baseAttack(baseAttack),
                                                                                                                    damage(damage),
                                                                                                                    defense(defense)
{
   // Validasi itemID
   if (itemID.length() != 3 || !std::all_of(itemID.begin(), itemID.end(), [](char c)
                                            { return c >= 'A' && c <= 'Z'; }))
   {
      throw std::invalid_argument("ItemID Tidak Valid");
   }
   if (rarity != "E" && rarity != "D" && rarity != "C" && rarity != "B" && rarity != "A" && rarity != "S")
   {
      throw std::invalid_argument("Rarity " + rarity + " tidak valid");
   }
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


