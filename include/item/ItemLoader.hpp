// #ifndef ITEM_LOADER_HPP
// #define ITEM_LOADER_HPP

// #include "item/Item.hpp"
// #include "item/Weapon.hpp"
// #include "item/Armor.hpp"
// #include "item/Potion.hpp"
// #include "item/Pendant.hpp"
// #include "../include/effect/Effect.hpp"
// #include <stdexcept>
// #include <fstream>
// #include <sstream>
// #include <memory>
// #include <vector>
// #include <unordered_map>

// class ItemLoader
// {
// public:
//    static std::vector<Item *> loadItemsFromFile(const std::string &filename);

//    Effect *createEffectByName(const std::string &name)
//    {
//       if (name == "healByStrength")
//          return new healByStrength();
//       if (name == "magicDamagebyIntelligence")
//          return new magicDamagebyIntelligence();
//       if (name == "lifeStealbyIntelligence")
//          return new lifeStealbyIntelligence();
//       if (name == "increaseMultiplier")
//          return new increaseMultiplier();
//       if (name == "acidicCorosion")
//          return new acidicCorosion();
//       if (name == "sneakyStab")
//          return new sneakyStab();
//       if (name == "boneShard")
//          return new boneShard();
//       if (name == "brutalStrike")
//          return new brutalStrike();
//       if (name == "pulverize")
//          return new pulverize();
//       if (name == "soulSiphon")
//          return new soulSiphon();
//       if (name == "infernalCurse")
//          return new infernalCurse();
//       if (name == "witheringTouch")
//          return new witheringTouch();

//       throw std::runtime_error("Unknown effect name: " + name);
//    }
// };

// #endif
