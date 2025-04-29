// #include "../../include/inventory/Inventory.hpp"
// #include "../../include/item/Item.hpp"
// #include <iostream>
// #include <iomanip>

// Inventory::Inventory()
// {
//    // Initialize all slots as empty
//    for (int i = 0; i < ROWS; ++i)
//    {
//       for (int j = 0; j < COLS; ++j)
//       {
//          backpack[i][j] = BackpackSlot();
//          grid[i][j] = ItemSlot();
//       }
//    }

//    // Initialize equipped items to nullptr
//    equippedWeapon = nullptr;
//    equippedHeadArmor = nullptr;
//    equippedBodyArmor = nullptr;
//    equippedLegArmor = nullptr;
//    equippedPendant = nullptr;
// }

// bool Inventory::addItem(std::unique_ptr<Item> item, size_t row, size_t col)
// {
//    if (row >= ROWS || col >= COLS)
//    {
//       std::cout << "Invalid slot position!\n";
//       return false;
//    }

//    // Check if slot is empty
//    if (!backpack[row][col].item)
//    {
//       backpack[row][col].item = std::move(item);
//       backpack[row][col].quantity = 1;
//       return true;
//    }

//    // If slot contains item, increase quantity if item is the same
//    if (backpack[row][col].item->getItemID() == item->getItemID() && backpack[row][col].quantity < MAX_STACK)
//    {
//       backpack[row][col].quantity++;
//       return true;
//    }

//    std::cout << "Slot is already occupied or max stack reached!\n";
//    return false;
// }

// Inventory &Inventory::operator+(std::unique_ptr<Item> item)
// {
//    for (int i = 0; i < ROWS; ++i)
//    {
//       for (int j = 0; j < COLS; ++j)
//       {
//          if (!backpack[i][j].item)
//          {
//             backpack[i][j].item = std::move(item);
//             backpack[i][j].quantity = 1;
//             return *this;
//          }
//       }
//    }

//    throw std::runtime_error("Inventory is full!");
// }

// void Inventory::removeItem(size_t row, size_t col, int count)
// {
//    if (row >= ROWS || col >= COLS)
//    {
//       std::cout << "Invalid slot position!\n";
//       return;
//    }

//    if (backpack[row][col].item && backpack[row][col].quantity >= count)
//    {
//       backpack[row][col].quantity -= count;
//       if (backpack[row][col].quantity == 0)
//       {
//          backpack[row][col].item = nullptr;
//       }
//    }
//    else
//    {
//       std::cout << "Not enough quantity to remove!\n";
//    }
// }

// void Inventory::equipItem(const std::string &itemID)
// {
//    for (int i = 0; i < ROWS; ++i)
//    {
//       for (int j = 0; j < COLS; ++j)
//       {
//          if (backpack[i][j].item && backpack[i][j].item->getItemID() == itemID)
//          {
//             std::unique_ptr<Item> item = std::move(backpack[i][j].item);

//             // Equip the item based on its type
//             if (dynamic_cast<Weapon *>(item.get()))
//             {
//                equippedWeapon = std::unique_ptr<Weapon>(dynamic_cast<Weapon *>(item.release()));
//             }
//             else if (auto *armor = dynamic_cast<Armor *>(item.get()))
//             {
//                if (armor->getArmorType() == "Head")
//                {
//                   equippedHeadArmor = std::unique_ptr<Armor>(dynamic_cast<Armor *>(item.release()));
//                }
//                else if (armor->getArmorType() == "Body")
//                {
//                   equippedBodyArmor = std::unique_ptr<Armor>(dynamic_cast<Armor *>(item.release()));
//                }
//                else if (armor->getArmorType() == "Leg")
//                {
//                   equippedLegArmor = std::unique_ptr<Armor>(dynamic_cast<Armor *>(item.release()));
//                }
//             }
//             else if (dynamic_cast<Pendant *>(item.get()))
//             {
//                equippedPendant = std::unique_ptr<Pendant>(dynamic_cast<Pendant *>(item.release()));
//             }
//             else
//             {
//                std::cout << "Item cannot be equipped!\n";
//                return;
//             }

//             // Remove item from backpack after equipping it
//             backpack[i][j].item = nullptr;
//             backpack[i][j].quantity = 0;
//             grid[i][j] = ItemSlot(); // Reset grid
//             return;
//          }
//       }
//    }

//    std::cout << "Item not found in inventory!\n";
// }

// void Inventory::displayGrid() const
// {
//    std::cout << "=================== Inventory ===================\n";
//    for (int i = 0; i < ROWS; ++i)
//    {
//       for (int j = 0; j < COLS; ++j)
//       {
//          if (backpack[i][j].item)
//          {
//             std::cout << "Slot[" << i << "][" << j << "]: " << backpack[i][j].item->getItemName()
//                       << " (x" << backpack[i][j].quantity << ")\n";
//          }
//          else
//          {
//             std::cout << "Slot[" << i << "][" << j << "]: Empty\n";
//          }
//       }
//    }
// }

// void Inventory::displayEquipped() const
// {
//    std::cout << "\n===================[ Equipped Item ]====================\n";
//    std::cout << "Weapon         : " << (equippedWeapon ? equippedWeapon->getItemName() : "-") << "\n";
//    std::cout << "Armor (Kepala) : " << (equippedHeadArmor ? equippedHeadArmor->getItemName() : "-") << "\n";
//    std::cout << "Armor (Badan)  : " << (equippedBodyArmor ? equippedBodyArmor->getItemName() : "-") << "\n";
//    std::cout << "Armor (Kaki)   : " << (equippedLegArmor ? equippedLegArmor->getItemName() : "-") << "\n";
//    std::cout << "Pendant        : " << (equippedPendant ? equippedPendant->getItemName() : "-") << "\n";
// }
