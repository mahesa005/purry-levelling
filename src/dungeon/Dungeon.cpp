#include "../../include/dungeon/Dungeon.hpp"
#include "../../include/utils/Rng.hpp"
#include "../../include/io/SaveManager.hpp"
#include "../../include/inventory/Inventory.hpp"
#include "../../include/globals.hpp"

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

extern std::vector<std::shared_ptr<Item>> itemMasterList;
extern std::vector<std::tuple<std::string, std::string, double>> mobLootTable;
extern Inventory<Item> playerInventory;

Dungeon::Dungeon(Unit &player, string &dungeonClass) : player(player), dungeonClass(dungeonClass)
{
    float doubleDungeonChance = randomFloat01();
    if (doubleDungeonChance < 0.1)
    {
        isDoubleDungeon = true;
    }
    else
    {
        isDoubleDungeon = false;
    }
    int numChambers;
    if (dungeonClass == "S")
    {
        numChambers = 6;
    }
    else if (dungeonClass == "A")
    {
        numChambers = 5;
    }
    else if (dungeonClass == "B")
    {
        numChambers = 4;
    }
    else if (dungeonClass == "C")
    {
        numChambers = 3;
    }
    else if (dungeonClass == "D")
    {
        numChambers = 2;
    }
    else if (dungeonClass == "E")
    {
        numChambers = 1;
    }
    else if (dungeonClass == "Special")
    {
        numChambers = 100;
    }
    bool isBoss = false;
    for (int i = 0; i < numChambers; i++)
    {
        if (i == numChambers - 1)
        {
            isBoss = true;
        }
        Chamber *chamber = new Chamber(player, dungeonClass, isBoss, isDoubleDungeon);
        chambers.push_back(chamber);
    }
}

Dungeon::~Dungeon()
{
}

void Dungeon::startDungeon()
{

    cout << BOLD << BLUE << "═══════════════════════════════════════════════" << RESET << endl;
    cout << BOLD << MAGENTA << "You have entered the dungeon of class " << dungeonClass << RESET << endl;
    cout << BOLD << RED << "⚔ You have encountered " << chambers.size() << " chambers!" << RESET << endl;
    cout << BLUE;
    if (isDoubleDungeon)
    {
        cout << BOLD << RED << "You have entered a double dungeon!" << endl;
    }
    cout << R"(
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣀⣀⡀⠒⠒⠦⣄⡀⠀⠀⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⢀⣤⣶⡾⠿⠿⠿⠿⣿⣿⣶⣦⣄⠙⠷⣤⡀⠀⠀⠀⠀
⠀⠀⠀⣠⡾⠛⠉⠀⠀⠀⠀⠀⠀⠀⠈⠙⠻⣿⣷⣄⠘⢿⡄⠀⠀⠀
⠀⢀⡾⠋⠀⠀⠀⠀⠀⠀⠀⠀⠐⠂⠠⢄⡀⠈⢿⣿⣧⠈⢿⡄⠀⠀
⢀⠏⠀⠀⠀⢀⠄⣀⣴⣾⠿⠛⠛⠛⠷⣦⡙⢦⠀⢻⣿⡆⠘⡇⠀⠀
⠀⠀⠀⠀⡐⢁⣴⡿⠋⢀⠠⣠⠤⠒⠲⡜⣧⢸⠄⢸⣿⡇⠀⡇⠀⠀
⠀⠀⠀⡼⠀⣾⡿⠁⣠⢃⡞⢁⢔⣆⠔⣰⠏⡼⠀⣸⣿⠃⢸⠃⠀⠀
⠀⠀⢰⡇⢸⣿⡇⠀⡇⢸⡇⣇⣀⣠⠔⠫⠊⠀⣰⣿⠏⡠⠃⠀⠀⢀
⠀⠀⢸⡇⠸⣿⣷⠀⢳⡈⢿⣦⣀⣀⣀⣠⣴⣾⠟⠁⠀⠀⠀⠀⢀⡎
⠀⠀⠘⣷⠀⢻⣿⣧⠀⠙⠢⠌⢉⣛⠛⠋⠉⠀⠀⠀⠀⠀⠀⣠⠎⠀
⠀⠀⠀⠹⣧⡀⠻⣿⣷⣄⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣠⡾⠃⠀⠀
⠀⠀⠀⠀⠈⠻⣤⡈⠻⢿⣿⣷⣦⣤⣤⣤⣤⣤⣴⡾⠛⠉⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠈⠙⠶⢤⣈⣉⠛⠛⠛⠛⠋⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀)"
         << RESET << endl;
    cout << BOLD << BLUE << "═══════════════════════════════════════════════" << RESET << endl;

    for (auto chamber : chambers)
    {
        chamber->startChamber();
        for (auto enemy : chamber->getDefeatedEnemies())
        {
            defeatedEnemies.push_back(enemy);
        }
        if (!chamber->playerLives())
        {
            cout << RED << "You have been defeated in the dungeon!" << RESET << endl;
            isCompleted = false;
            break;
        }
    }
    if (isCompleted)
    {
        cout << GREEN << "You have completed the dungeon!" << RESET << endl;
    }
    receipt();
}

int calculateExpDrop(int mobLevel, int playerLevel)
{
    float baseExp = 50.0f;
    float levelMultiplier = pow(1.1, mobLevel);
    float penaltyFactor = 1.0f;

    if (playerLevel > mobLevel)
    {
        int levelDiff = playerLevel - mobLevel;
        penaltyFactor = std::max(0.1f, 1.0f - 0.05f * levelDiff);
    }

    int baseValue = static_cast<int>(baseExp * levelMultiplier * penaltyFactor);
    int minExp = static_cast<int>(baseValue * 0.8f);
    int maxExp = static_cast<int>(baseValue * 1.2f);

    return randomIntInRange(minExp, maxExp);
}

int calculateGoldDrop(int mobLevel)
{
    float baseGold = 10.0f;
    float levelMultiplier = pow(1.08, mobLevel);
    int baseValue = static_cast<int>(baseGold * levelMultiplier);

    int minGold = static_cast<int>(baseValue * 0.85f);
    int maxGold = static_cast<int>(baseValue * 1.15f);

    int gold = randomIntInRange(minGold, maxGold);

    // if (isBoss)
    // {
    //     gold *= 3;
    // }

    return gold;
}

void Dungeon::receipt()
{
    int totalExp = 0;
    int totalGold = 0;
    cout << BOLD << BLUE << "═══════════════════════════════════════════════" << RESET << endl;
    cout << BOLD << MAGENTA << "BATTLE RECAP" << RESET << endl;
    if (isCompleted)
    {
        cout << BOLD << GREEN << "Congrats You have completed the dungeon!" << RESET << endl;
    }
    else
    {
        cout << BOLD << RED << "You have failed to conquer the dungeon!" << RESET << endl;
    }
    cout << BOLD << BLUE << "═══════════════════════════════════════════════" << RESET << endl;
    cout << BOLD << MAGENTA << "You have defeated " << defeatedEnemies.size() << " enemies!" << RESET << endl;
    cout << BOLD << BLUE << "═══════════════════════════════════════════════" << RESET << endl;
    for (auto enemy : defeatedEnemies)
    {
        int expDrop = calculateExpDrop(enemy->getLevel(), player.getLevel());
        int goldDrop = calculateGoldDrop(enemy->getLevel());
        cout << RED << enemy->getName() << " (Level " << enemy->getLevel() << ")" << RESET;
        cout << GREEN << "  +EXP: " << expDrop << RESET;
        cout << YELLOW << "  +GOLD: " << goldDrop << RESET << endl;
        static_cast<Character *>(&player)->addCharacterExp(expDrop);
        static_cast<Character *>(&player)->addCharacterGold(goldDrop);
        totalExp += expDrop;
        totalGold += goldDrop;
    }
    cout << BOLD << BLUE << "═══════════════════════════════════════════════" << RESET << endl;
    cout << GREEN << "You have gained +" << totalExp << " experience!" << RESET << endl;
    cout << YELLOW << "You have gained +" << totalGold << " gold!" << RESET << endl;
    if (isDoubleDungeon)
    {
        cout << BOLD << BLUE << "DOUBLE DUNGEON BONUS!!!" << RESET << endl;
        cout << GREEN << "You have gained +" << totalExp * 2 << " experience!" << RESET << endl;
        cout << YELLOW << "You have gained +" << totalGold * 2 << " gold!" << RESET << endl;
        static_cast<Character *>(&player)->addCharacterExp(totalExp);
        static_cast<Character *>(&player)->addCharacterGold(totalGold);
    }
    cout << BOLD << BLUE << "═══════════════════════════════════════════════" << RESET << endl;
    cout << BOLD << MAGENTA << "Item Gained:  "<< RESET << endl;
    for (auto enemy : defeatedEnemies)
    {
        float lootChance = randomFloat01();
        float  chance = 0;
        for(auto item : enemy->getLootProbabilities())
        {
            chance += item.second;
            if (lootChance < chance)
            {
                for (auto &items : itemMasterList){
                    if (items->getItemID() == item.first)
                    {
                        playerInventory.addItem(items.get(),1);
                        cout << GREEN << "You have gained " << items->getItemName()<< RESET << endl;
                        break;
                    }
                }
            }
        }
    }

    Character *playerCharacter = static_cast<Character *>(&player);
    playerCharacter->reset();
    cout << MAGENTA << "press any key to continue..." << RESET << endl;
    cin.ignore();
}
