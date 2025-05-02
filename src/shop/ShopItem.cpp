#include "../../include/shop/ShopItem.hpp"

ShopItem::ShopItem(double basePrice, int stock, Item *item) : basePrice(basePrice), stock(stock), item(item)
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
   string rarity = item->getRarity(); // Ambil rarity dari item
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

void ShopItem::addStock(int amount)
{
   stock += amount;
}

void ShopItem::removeStock(int amount)
{
   stock -= amount;
}