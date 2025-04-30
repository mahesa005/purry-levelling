#include "../../include/shop/ShopItem.hpp"

ShopItem::ShopItem(std::string itemName, std::string rarity, double basePrice, int stock) : Item(itemID, itemName, itemType, rarity, baseStat, isConsumable)
{
}

ShopItem::~ShopItem()
{
}

void ShopItem::setStock(int stock)
{
   this->stock = stock;
}
double ShopItem::getBuyPrice(double basePrice) const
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

double ShopItem::getSellPrice(double basePrice) const
{
   return this->getBuyPrice(basePrice) * 0.7;
}