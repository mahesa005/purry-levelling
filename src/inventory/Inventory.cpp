#include "../../include/inventory/Inventory.hpp"
#include "../../include/item/Item.hpp"
#include "../../include/item/Potion.hpp" 
#include "../../include/effect/effect.hpp"
#include <iostream>
#include <iomanip>

Inventory::Inventory() {}

bool Inventory::addItem(std::unique_ptr<Item> item, size_t row, size_t col)
{
   if (grid[row][col].itemID == "")
   {
      grid[row][col] = ItemSlot(item->getItemID(), 1);
      return true;
   }
   if (grid[row][col].itemID == item->getItemID() && grid[row][col].count < MAX_STACK)
   {
      grid[row][col].count++;
      return true;
   }
   return false; // Inventory slot full or invalid item
}

void Inventory::removeItem(size_t row, size_t col, int count)
{
   if (grid[row][col].count >= count)
   {
      grid[row][col].count -= count;
      if (grid[row][col].count == 0)
      {
         grid[row][col] = ItemSlot(); // Clear slot
      }
   }
   else
   {
      std::cerr << "Not enough items to remove!" << std::endl;
   }
}

void Inventory::equipItem(const std::string &itemID)
{
   // Simplified: You would check for the item ID and assign it to the appropriate slot.
   // Example: Equip weapon, armor, pendant
   if (itemID == "Weapon")
   {
      // Equip Weapon logic
   }
   // Add logic for other item types (Armor, Pendant)
}

void Inventory::displayGrid() const
{
   std::cout << "\n===================[ Penyimpanan ]====================\n";
   std::cout << "      ";
   for (char c = 'A'; c <= 'H'; ++c)
      std::cout << " " << c << "   ";
   std::cout << "\n";

   for (int i = 0; i < ROWS; ++i)
   {
      std::cout << " +";
      for (int j = 0; j < COLS; ++j)
      {
         std::cout << "-----+";
      }
      std::cout << "\n";

      std::cout << std::setw(2) << i + 1 << " |";
      for (int j = 0; j < COLS; ++j)
      {
         if (grid[i][j].itemID != "")
         {
            std::cout << std::setw(4) << grid[i][j].itemID
                      << "(" << std::setw(2) << grid[i][j].count << ")|";
         }
         else
         {
            std::cout << "     |";
         }
      }
      std::cout << "\n";
   }

   std::cout << " +";
   for (int j = 0; j < COLS; ++j)
   {
      std::cout << "-----+";
   }
   std::cout << "\n";
}

void Inventory::displayEquipped() const
{
   std::cout << "\n===================[ Equipped Item ]====================\n";
   std::cout << "Weapon         : " << (equippedWeapon ? equippedWeapon->getItemName() : "-") << "\n";
   std::cout << "Armor (Kepala) : " << (equippedHeadArmor ? equippedHeadArmor->getItemName() : "-") << "\n";
   std::cout << "Armor (Badan)  : " << (equippedBodyArmor ? equippedBodyArmor->getItemName() : "-") << "\n";
   std::cout << "Armor (Kaki)   : " << (equippedLegArmor ? equippedLegArmor->getItemName() : "-") << "\n";
   std::cout << "Pendant        : " << (equippedPendant ? equippedPendant->getItemName() : "-") << "\n";

}
const std::string& Inventory::getItemIDAt(int row, int col) const {
   return grid[row][col].itemID;
}

int Inventory::getTotalStackAt(int row, int col) const {
   return grid[row][col].count;
}

int Inventory::getRowCount() {
   return ROWS;
}

int Inventory::getColCount() {
   return COLS;
}

std::unique_ptr<Item> Inventory::createItemFromID(const std::string& itemId) {
   std::vector<Effect*> dummyEffects; 
   if (itemId.find("WPN") == 0) return std::make_unique<Weapon>(itemId, itemId, "Common", 0.0, dummyEffects);
   if (itemId.find("ARM") == 0) return std::make_unique<Armor>(itemId, itemId, "Common", 0.0, dummyEffects);
   if (itemId.find("PTN") == 0) return std::make_unique<Potion>(itemId, itemId, "Common", 0.0, dummyEffects);
   if (itemId.find("PDN") == 0) return std::make_unique<Pendant>(itemId, itemId, "Common", 0.0, dummyEffects);
   return nullptr;
}
void Inventory::setSlot(int row, int col, const std::string& itemId, int count) {
   grid[row][col].itemID = itemId;
   grid[row][col].count = count;
}
void Inventory::setItemAt(int row, int col, const std::string& itemId, int count) {
   grid[row][col].itemID = itemId;
   grid[row][col].count = count;
}