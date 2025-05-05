#include "../../include/dungeon/Chamber.hpp"
#include "../../include/utils/Rng.hpp"
#include "../../include/utils/inputHandler.hpp"
#include "../../include/inventory/Equipment.hpp"
#include "../../include/inventory/Inventory.hpp"
#include <iostream>


#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define WHITE "\033[37m"
#define BOLD "\033[1m"
#define UNDERLINE "\033[4m"

extern string path;
extern Equipment playerEquipment;
extern Inventory<Item> playerInventory;

using namespace std;

Chamber::Chamber(Unit &player, string &dungeonClass, bool isBoss, bool isDoubleDungeon)
    : player(player), dungeonClass(dungeonClass), isBoss(isBoss), isDoubleDungeon(isDoubleDungeon)
{
    int numEnemies = randomIntInRange(1, 3);
    int enemyType, level;

    if (dungeonClass == "S")
    {
        for (int i = 0; i < numEnemies; i++)
        {
            enemyType = randomIntInRange(1, 4);
            level = randomIntInRange(50, 100);
            if (isDoubleDungeon)
                level *= 2;
            if (enemyType == 1)
            {
                enemies.push_back(new Goblin(level));
            }
            else if (enemyType == 2)
            {
                enemies.push_back(new Slime(level));
            }
            else if (enemyType == 3)
            {
                enemies.push_back(new Skeleton(level));
            }
            else if (enemyType == 4)
            {
                enemies.push_back(new Orc(level));
            }
        }
        level = randomIntInRange(50, 100);
    }
    else if (dungeonClass == "A")
    {
        for (int i = 0; i < numEnemies; i++)
        {
            enemyType = randomIntInRange(1, 4);
            level = randomIntInRange(30, 70);
            if (isDoubleDungeon)
                level *= 2;
            if (enemyType == 1)
            {
                enemies.push_back(new Goblin(level));
            }
            else if (enemyType == 2)
            {
                enemies.push_back(new Slime(level));
            }
            else if (enemyType == 3)
            {
                enemies.push_back(new Skeleton(level));
            }
            else if (enemyType == 4)
            {
                enemies.push_back(new Orc(level));
            }
        }
        level = randomIntInRange(30, 70);
    }
    else if (dungeonClass == "B")
    {
        for (int i = 0; i < numEnemies; i++)
        {
            enemyType = randomIntInRange(1, 4);
            level = randomIntInRange(20, 50);
            if (isDoubleDungeon)
                level *= 2;
            if (enemyType == 1)
            {
                enemies.push_back(new Goblin(level));
            }
            else if (enemyType == 2)
            {
                enemies.push_back(new Slime(level));
            }
            else if (enemyType == 3)
            {
                enemies.push_back(new Skeleton(level));
            }
            else if (enemyType == 4)
            {
                enemies.push_back(new Orc(level));
            }
        }
        level = randomIntInRange(20, 50);
    }
    else if (dungeonClass == "C")
    {
        for (int i = 0; i < numEnemies; i++)
        {
            enemyType = randomIntInRange(1, 4);
            level = randomIntInRange(10, 35);
            if (isDoubleDungeon)
                level *= 2;
            if (enemyType == 1)
            {
                enemies.push_back(new Goblin(level));
            }
            else if (enemyType == 2)
            {
                enemies.push_back(new Slime(level));
            }
            else if (enemyType == 3)
            {
                enemies.push_back(new Skeleton(level));
            }
            else if (enemyType == 4)
            {
                enemies.push_back(new Orc(level));
            }
        }
        level = randomIntInRange(10, 35);
    }
    else if (dungeonClass == "D")
    {
        for (int i = 0; i < numEnemies; i++)
        {
            enemyType = randomIntInRange(1, 4);
            level = randomIntInRange(0, 25);
            if (isDoubleDungeon)
                level *= 2;
            if (enemyType == 1)
            {
                enemies.push_back(new Goblin(level));
            }
            else if (enemyType == 2)
            {
                enemies.push_back(new Slime(level));
            }
            else if (enemyType == 3)
            {
                enemies.push_back(new Skeleton(level));
            }
            else if (enemyType == 4)
            {
                enemies.push_back(new Orc(level));
            }
        }
        level = randomIntInRange(0, 25);
    }
    else if (dungeonClass == "E")
    {
        for (int i = 0; i < numEnemies; i++)
        {
            enemyType = randomIntInRange(1, 4);
            level = randomIntInRange(0, 10);
            if (enemyType == 1)
            {
                enemies.push_back(new Goblin(level));
            }
            else if (enemyType == 2)
            {
                enemies.push_back(new Slime(level));
            }
            else if (enemyType == 3)
            {
                enemies.push_back(new Skeleton(level));
            }
            else if (enemyType == 4)
            {
                enemies.push_back(new Orc(level));
            }
        }
        level = randomIntInRange(0, 10);
    }
    else
    {
        for (int i = 0; i < numEnemies; i++)
        {
            enemyType = randomIntInRange(1, 4);
            level = randomIntInRange(0, 150);
            if (isDoubleDungeon)
                level *= 2;
            if (enemyType == 1)
            {
                enemies.push_back(new Goblin(level));
            }
            else if (enemyType == 2)
            {
                enemies.push_back(new Slime(level));
            }
            else if (enemyType == 3)
            {
                enemies.push_back(new Skeleton(level));
            }
            else if (enemyType == 4)
            {
                enemies.push_back(new Orc(level));
            }
        }
        level = randomIntInRange(0, 150);
    }
    if (isBoss)
    {
        int boss = randomIntInRange(1, 4);
        if (boss == 1)
        {
            enemies.push_back(new Ogre(level));
        }
        else if (boss == 2)
        {
            enemies.push_back(new DemonLord(level));
        }
        else if (boss == 3)
        {
            enemies.push_back(new DarkKnight(level));
        }
        else if (boss == 4)
        {
            enemies.push_back(new Lich(level));
        }
    }
}

bool Chamber::enemyLives()
{
    bool anyAlive = false;
    for (auto enemy : enemies)
    {
        if (enemy->getHealth() > 0)
        {
            anyAlive = anyAlive || true;
        }
        else
        {
            anyAlive = anyAlive || false;
        }
    }
    return anyAlive;
}

bool Chamber::playerLives()
{
    return player.getHealth() > 0;
}

void Chamber::checkDead()
{
    for (auto it = enemies.begin(); it != enemies.end();)
    {
        if ((*it)->getHealth() <= 0)
        {
            cout << BOLD << RED << "☠️ " << (*it)->getName() << " meets their end. One less threat in this cursed realm..." << RESET << endl;
            defeatedEnemies.push_back(*it);
            it = enemies.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

vector<Mob *> Chamber::getDefeatedEnemies()
{
    return defeatedEnemies;
}

vector<Mob *> Chamber::getEnemies()
{
    return enemies;
}

void Chamber::startChamber()
{
    if (path == "")
    {
        path = "config/";
    }
    loadLootFromFile(path + "mobloot.txt", enemies);
    cout << BOLD << BLUE << "═══════════════════════════════════════════════" << RESET << endl;
    cout << BOLD << MAGENTA << "You have entered a chamber of class " << dungeonClass << RESET << endl;
    cout << BOLD << RED << "⚔ You have encountered " << enemies.size() << " enemies!" << RESET << endl;
    cout << BOLD << BLUE << "═══════════════════════════════════════════════" << RESET << endl;
    cout << BOLD << GREEN << "You have " << player.getHealth() << " HP!" << RESET << endl;
    cout << BOLD << BLUE << "═══════════════════════════════════════════════" << RESET << endl;
    for (auto enemy : enemies)
    {
        bool isBoss = (enemy->getName() == "Ogre" || enemy->getName() == "DemonLord" ||
                       enemy->getName() == "DarkKnight" || enemy->getName() == "Lich");

        if (isBoss)
        {
            cout << BOLD << RED << "⚠️  A POWERFUL PRESENCE APPROACHES... ⚠️\n"
                 << RESET;
            cout << BOLD << MAGENTA << "💀 BOSS ENCOUNTER 💀\n"
                 << RESET;
            cout << BOLD << WHITE << "Prepare yourself for the wrath of "
                 << enemy->getName() << "!" << RESET << endl;
        }
        else
        {
            cout << BOLD << GREEN << "A wild " << enemy->getName() << " has appeared!" << RESET << endl;
        }

        cout << CYAN << "Name  : " << RESET << enemy->getName() << " (Level " << enemy->getLevel() << ")" << endl;
        cout << RED << "HP    : " << enemy->getHealth() << RESET << endl;
        cout << YELLOW << "Status: Has been Spawned\n" << RESET;
        cout << BOLD << BLUE << "═══════════════════════════════════════════════\n"<< RESET;
    }

    int enemyIndex = 0;
    
    
    while (true)
    {
        if (enemyIndex >= enemies.size())
        {
            enemyIndex = 0;
        }
        cout << CYAN << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << RESET << endl;
        cout << BOLD << GREEN << "🎮 Your Turn" << RESET << endl;
        effectsApplied();
        cout << BOLD << BLUE << "═══════════════════════════════════════════════" << RESET << endl;
        
        Armor *armor = dynamic_cast<Armor *>(playerEquipment.getArmorBody());
        Armor *armorLegs = dynamic_cast<Armor *>(playerEquipment.getArmorFoot());
        Armor *armorHead = dynamic_cast<Armor *>(playerEquipment.getArmorHead());
        Pendant *pendant = dynamic_cast<Pendant *>(playerEquipment.getPendant());

        if (armor == nullptr && armorLegs == nullptr && armorHead == nullptr && pendant == nullptr)
        {
        }
        else{
            cout << BOLD << MAGENTA << "Current Equipment Effect: " << RESET << endl;
        }
        if (armor != nullptr)
        {
            for (auto effect : armor->getEffects())
            {
                if (effect->getOneParam())
                {
                    effect->apply(player);
                }
            }
        }
        if (armorLegs != nullptr)
        {
            for (auto effect : armorLegs->getEffects())
            {
                if (effect->getOneParam())
                {
                    effect->apply(player);
                }
            }
        }
        if (armorHead != nullptr)
        {
            for (auto effect : armorHead->getEffects())
            {
                if (effect->getOneParam())
                {
                    effect->apply(player);
                }
            }
        }
        if (pendant != nullptr)
        {
            for (auto effect : pendant->getEffects())
            {
                if (effect->getOneParam())
                {
                    effect->apply(player);
                }
            }
        }
        
        if (!player.getStunned())
        {
            while (true)
            {
                Necromancer *necromancer = dynamic_cast<Necromancer *>(&player);

                if (necromancer != nullptr && necromancer->getSummonState())
                {
                    cout << BOLD << MAGENTA << "Current Minion Attack " << RESET << endl;
                    necromancer->minionAttack(*enemies[enemyIndex]);
                }
                cout << YELLOW << "Select your action:" << RESET << endl;
                cout << BOLD << " [1] " << RESET << "Attack" << endl;
                cout << BOLD << " [2] " << RESET << "Use Skill" << endl;
                cout << BOLD << " [3] " << RESET << "Use Item" << endl;
                cout << BOLD << " [4] " << RESET << "Heal" << endl;
                cout << BOLD << " [5] " << RESET << "Show Status" << endl;
                cout << BOLD << " [6] " << RESET << "Show Enemy Status" << endl;
                cout << BOLD << " [7] " << RESET << "Show Active Effects" << endl;

                int choice = getPlayerInput(1, 7);

                if (choice == 1)
                {
                    cout << GREEN << "→ You chose to attack!" << RESET << endl;
                    cout << CYAN << "Choose your target:" << RESET << endl;
                    for (int i = 0; i < enemies.size(); i++)
                    {
                        cout << " [" << i + 1 << "] " << enemies[i]->getName()
                             << " - " << RED << "HP: " << enemies[i]->getHealth() << RESET << endl;
                    }

                    int target = getPlayerInput(1, enemies.size());
                    player.attack(*enemies[target - 1]);
                    Item *item = playerEquipment.getWeapon();
                    if (item != nullptr)
                    {
                        Weapon *weapon = dynamic_cast<Weapon *>(item);
                        for(auto effect : weapon->getEffects())
                        {
                            if(effect->getOneParam()){
                                effect->apply(*enemies[target - 1]);
                                enemies[target - 1]->displayInfo();
                            }
                            else{
                                effect->apply(*enemies[target - 1], player);
                            }
                        }
                    }
                    break;
                }
                else if (choice == 2)
                {
                    cout << GREEN << "→ You chose to use a skill!" << RESET << endl;

                    cout << CYAN << "Choose your target:" << RESET << endl;
                    for (int i = 0; i < enemies.size(); i++)
                    {
                        cout << " [" << i + 1 << "] " << enemies[i]->getName()
                             << " - " << RED << "HP: " << enemies[i]->getHealth() << RESET << endl;
                    }

                    int target = getPlayerInput(1, enemies.size());

                    cout << CYAN << "Choose your skill:" << RESET << endl;
                    for (int i = 0; i < player.getSkills().size(); i++)
                    {
                        cout << " [" << i + 1 << "] " << player.getSkills()[i].getName() << endl;
                    }

                    int skill = getPlayerInput(1, player.getSkills().size());
                    player.useSkill(&player.getSkills()[skill - 1], *enemies[target - 1]);
                    break;
                }
                else if (choice == 3)
                {
                    cout << GREEN << "→ You chose to use an item!" << RESET << endl;
                    cout << CYAN << "Choose your item:" << RESET << endl;
                    playerInventory.displayGrid();
                    int row, col;
                    std::cout << "Pilih item yang ingin digunakan (row col): ";
                    std::cin >> row >> col;
                    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
                    {
                        cout << RED << "⛔ Invalid slot selected!" << RESET << endl;
                        continue;
                    }
                    if (playerInventory.getItemBackpack(row, col) == nullptr)
                    {
                        cout << RED << "⛔ Slot is empty!" << RESET << endl;
                        continue;
                    }
                    
                    Potion *tempPotion = dynamic_cast<Potion *>(playerInventory.getItemBackpack(row, col));

                    if (tempPotion == nullptr)
                    {
                        cout << RED << "⛔ No item selected!" << RESET << endl;
                        continue;
                    }
                    for(auto effect : tempPotion->getEffects())
                    {
                        if (effect->getOneParam())
                        {
                            effect->apply(player);
                        }
                        else
                        {
                            effect->apply(*enemies[enemyIndex], player);
                        }
                    }
                    break;
                }
                else if (choice == 4)
                {
                    cout << GREEN << "→ You chose to heal!" << RESET << endl;
                    player.heal();
                    break;
                }
                else if (choice == 5)
                {
                    cout << CYAN << "→ Showing your status..." << RESET << endl;
                    player.displayInfo();
                }
                else if (choice == 6)
                {
                    cout << CYAN << "→ Enemy Status:" << RESET << endl;
                    for (int i = 0; i < enemies.size(); i++)
                    {
                        cout << "--------------------------------------------------" << endl;
                        enemies[i]->displayInfo();
                    }

                }
                else if (choice == 7)
                {
                    cout << CYAN << "→ Active Effects:" << RESET << endl;
                    if (player.getActiveEffects().empty())
                    {
                        cout << YELLOW << "⚠ No active effects." << RESET << endl;
                    }
                    else
                    {
                        for (int i = 0; i < player.getActiveEffects().size(); i++)
                        {
                            cout << " [" << i + 1 << "] " << player.getActiveEffects()[i]->getName() << endl;
                        }
                    }
                }
            }
        }
        else
        {
            cout << RED << "⛔ You are stunned and skip this turn!" << RESET << endl;
            player.setStunned(false);
        }

        checkDead();

        if (!playerLives())
        {
            cout << BOLD << RED << "☠ You have been defeated!" << RESET << endl;
            break;
        }
        else if (!enemyLives())
        {
            cout << BOLD << GREEN << "🎉 You have defeated all enemies!" << RESET << endl;
            break;
        }

        cout << CYAN << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << RESET << endl;
        effectsApplied();
        
        if (enemies[enemyIndex]->getStunned())
        {
            cout << RED << enemies[enemyIndex]->getName() << " is stunned and skips this turn!" << RESET << endl;
            enemies[enemyIndex]->setStunned(false);
        }
        else
        {
            cout << RED << "💢 Enemy turn!" << RESET << endl;
            enemies[enemyIndex]->turn(player);
        }
        enemyIndex++;

        if (!playerLives())
        {
            cout << BOLD << RED << "☠ You have been defeated!" << RESET << endl;
            break;
        }
        else if (!enemyLives())
        {
            cout << BOLD << GREEN << "🎉 You have defeated all enemies!" << RESET << endl;
            break;
        }
    }
}

Chamber::~Chamber()
{
}

int Chamber::getPlayerInput(int min, int max)
{
    int choice;
    while (true)
    {
        try
        {
            cout << "Enter your choice (" << min << "-" << max << "): ";
            choice = getUserInputInt();
            if (choice < min || choice > max)
            {
                throw OutOfRangeInputException();
            }
            return choice;
        }
        catch (const std::exception &e)
        {
            std::cout << "Error: " << e.what() << std::endl;
        }
    }
}



void Chamber::effectsApplied()
{
    if (!player.getActiveEffects().empty())
    {
        cout << BOLD << YELLOW << "Current Player Active Effects:" << RESET << endl;
        for (auto effect : player.getActiveEffects())
        {
            if (effect->getOneParam())
            {
                effect->apply(player);
            }
            else
            {
            for (auto enemy : enemies)
            {
                if (enemy->getSkills().front().getEffect() == effect)
                {
                    if (effect->getOneParam())
                    {
                        effect->apply(player);
                    }
                    else
                    {
                        effect->apply(player, *enemy);
                    }
                    if (effect->getRemainingDuration() == 0)
                    {
                        effect->remove(player);
                    }
                }
            }
            for (auto enemy : defeatedEnemies)
            {
                if (enemy->getSkills().front().getEffect() == effect)
                {
                    if (effect->getOneParam())
                    {
                        effect->apply(player);
                    }
                    else
                    {
                        effect->apply(player, *enemy);
                    }
                    if (effect->getRemainingDuration() == 0)
                    {
                        effect->remove(player);
                    }
                }
            }
        }
        }
    }
    bool printed = false;
    for (auto enemy : enemies)
    {
        if (!enemy->getActiveEffects().empty())
        {
            if (!printed)
            {
                cout << BOLD << YELLOW << "Current Enemy Active Effects:" << RESET << endl;
                printed = true;
            }
            for (auto effect : enemy->getActiveEffects())
            {
                if (effect->getOneParam())
                {
                    effect->apply(*enemy);
                }
                else
                {
                    effect->apply(*enemy, player);
                }
                if (effect->getDuration() == 0)
                {
                    effect->remove(*enemy);
                }
            }
        }
    }
}