// #<ROW INDEX> <COL INDEX> <ITEM ID> <TOTAL STACK>
// 0 0 PHP 24
// 0 1 MNP 30


// // Implementasi InventorySlot
// InventorySlot::InventorySlot(std::unique_ptr<Item> i, int c) : item(std::move(i)), count(c) {}

// // Implementasi Inventory
// Inventory::Inventory() {
//     for (auto& row : backpack) {
//         for (auto& slot : row) {
//             slot = nullptr;
//         }
//     }
// }

// bool Inventory::addItem(std::unique_ptr<Item> item) {
//     for (auto& row : backpack) {
//         for (auto& slot : row) {
//             if (slot && slot->getItem()->getItemID() == item->getItemID() && slot->getCount() < MAX_STACK) {
//                 slot->addCount(1);
//                 return true;
//             }
//         }
//     }

//     for (auto& row : backpack) {
//         for (auto& slot : row) {
//             if (!slot) {
//                 slot = std::make_unique<InventorySlot>(std::move(item), 1);
//                 return true;
//             }
//         }
//     }

//     throw std::runtime_error("Inventory penuh!");
// }

// Inventory& Inventory::operator+(std::unique_ptr<Item> item) {
//     addItem(std::move(item));
//     return *this;
// }

// std::unique_ptr<Item> Inventory::removeItem(std::string_view itemID, int count) {
//     for (auto& row : backpack) {
//         for (auto& slot : row) {
//             if (slot && slot->getItem()->getItemID() == itemID) {
//                 if (slot->getCount() >= count) {
//                     slot->addCount(-count);
//                     auto item = Item::createItem(slot->getItem()->getItemID(), slot->getItem()->getName(),
//                                                 slot->getItem()->getType(), ArmorType::Body, // Default untuk non-armor
//                                                 slot->getItem()->getRarity(), slot->getItem()->getLevel(),
//                                                 slot->getItem()->getScaledStat());
//                     if (slot->getCount() == 0) {
//                         slot = nullptr;
//                     }
//                     return item;
//                 }
//                 throw std::runtime_error("Jumlah item tidak cukup!");
//             }
//         }
//     }
//     throw std::runtime_error("Item tidak ditemukan di backpack!");
// }

// void Inventory::equipItem(std::string_view itemID) {
//     for (auto& row : backpack) {
//         for (auto& slot : row) {
//             if (slot && slot->getItem()->getItemID() == itemID) {
//                 auto item = removeItem(itemID);
//                 switch (item->getType()) {
//                     case ItemType::Weapon:
//                         if (equippedWeapon) addItem(std::move(*equippedWeapon));
//                         equippedWeapon = std::move(item);
//                         break;
//                     case ItemType::Armor: {
//                         auto* armor = dynamic_cast<Armor*>(item.get());
//                         if (!armor) throw std::runtime_error("Invalid armor type!");
//                         switch (armor->getArmorType()) {
//                             case ArmorType::Head:
//                                 if (equippedHeadArmor) addItem(std::move(*equippedHeadArmor));
//                                 equippedHeadArmor = std::move(item);
//                                 break;
//                             case ArmorType::Body:
//                                 if (equippedBodyArmor) addItem(std::move(*equippedBodyArmor));
//                                 equippedBodyArmor = std::move(item);
//                                 break;
//                             case ArmorType::Leg:
//                                 if (equippedLegArmor) addItem(std::move(*equippedLegArmor));
//                                 equippedLegArmor = std::move(item);
//                                 break;
//                             case ArmorType::Arm:
//                                 if (equippedArmArmor) addItem(std::move(*equippedArmArmor));
//                                 equippedArmArmor = std::move(item);
//                                 break;
//                         }
//                         break;
//                     }
//                     case ItemType::Pendant:
//                         if (equippedPendant) addItem(std::move(*equippedPendant));
//                         equippedPendant = std::move(item);
//                         break;
//                     default:
//                         addItem(std::move(item));
//                         throw std::runtime_error("Item tidak bisa di-equip!");
//                 }
//                 return;
//             }
//         }
//     }
//     throw std::runtime_error("Item tidak ditemukan di backpack!");
// }

// void Inventory::displayBackpack() const {
//     std::cout << "===================[ Penyimpanan ]====================\n"
//               << "     A     B     C     D     E     F     G     H\n";
//     for (size_t i = 0; i < ROWS; ++i) {
//         std::cout << "+-----+-----+-----+-----+-----+-----+-----+-----+\n"
//                   << std::setw(2) << std::setfill('0') << (i + 1) << " ";
//         for (size_t j = 0; j < COLS; ++j) {
//             std::cout << "|";
//             if (backpack[i][j]) {
//                 std::cout << std::setw(3) << backpack[i][j]->getItem()->getItemID() << "("
//                           << std::setw(2) << std::setfill('0') << backpack[i][j]->getCount() << ")";
//             } else {
//                 std::cout << "     ";
//             }
//         }
//         std::cout << "|\n";
//     }
//     std::cout << "+-----+-----+-----+-----+-----+-----+-----+-----+\n";

//     int emptySlots = 0;
//     for (const auto& row : backpack) {
//         for (const auto& slot : row) {
//             if (!slot) emptySlots++;
//         }
//     }
//     std::cout << "Total slot kosong: " << emptySlots << "\n";
// }

// void Inventory::displayEquipped() const {
//     std::cout << "===================[ Equipped Item ]====================\n"
//               << "Weapon         : " << (equippedWeapon ? (*equippedWeapon)->getName() : "None") << "\n"
//               << "Armor (Kepala) : " << (equippedHeadArmor ? (*equippedHeadArmor)->getName() : "None") << "\n"
//               << "Armor (Badan)  : " << (equippedBodyArmor ? (*equippedBodyArmor)->getName() : "None") << "\n"
//               << "Armor (Kaki)   : " << (equippedLegArmor ? (*equippedLegArmor)->getName() : "None") << "\n"
//               << "Armor (Tangan) : " << (equippedArmArmor ? (*equippedArmArmor)->getName() : "None") << "\n"
//               << "Pendant        : " << (equippedPendant ? (*equippedPendant)->getName() : "None") << "\n"
//               << "=======================================================\n";
// }