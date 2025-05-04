#ifndef GLOBALS_HPP
#define GLOBALS_HPP

#include "inventory/Inventory.hpp"
#include "inventory/Equipment.hpp"
#include "shop/Shop.hpp"
#include "item/Item.hpp"
#include "unit/character/Character.hpp"
#include "skill/SkillPath.hpp"
#include <vector>
#include <memory>
#include <tuple>

extern Inventory<Item> playerInventory;
extern Equipment playerEquipment;
extern Shop gameShop;
extern std::vector<std::tuple<std::string, std::string, double>> mobLootTable;
extern std::vector<std::shared_ptr<Item>> itemMasterList;
extern Character* playerCharacter;
extern vector<SkillPath *> skillPaths;

#endif