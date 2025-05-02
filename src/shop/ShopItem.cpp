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
bool ShopItem::operator==(std::unique_ptr<ShopItem> &other) const
{
   return (item->getItemID() == other->item->getItemID()) && item->getItemName() == other->item->getItemName();
}

void ShopItem::addStock(int amount)
{
   int stock = stock + amount;
}
void ShopItem::removeStock(int amount)
{
   int stock = stock - amount;
}

void ShopItem::addItem(std::unique_ptr<Item> item, Character &character)
{
   if (item)
   {
      inventory.push_back(std::move(item));
      std::cout << "Item " << inventory.back()->getItemID() << " ditambahkan ke inventaris ShopItem." << std::endl;
   }
}

// Menghapus item dari inventaris berdasarkan ID
std::unique_ptr<Item> ShopItem::removeItem(const std::string &itemID, Character &character)
{
   for (auto it = inventory.begin(); it != inventory.end(); ++it)
   {
      if ((*it)->getItemID() == itemID)
      {
         std::unique_ptr<Item> item = std::move(*it);
         inventory.erase(it);
         std::cout << "Item " << itemID << " dihapus dari inventaris ShopItem." << std::endl;
         return item;
      }
   }
   std::cout << "Item " << itemID << " tidak ditemukan di inventaris ShopItem!" << std::endl;
   return nullptr;
}