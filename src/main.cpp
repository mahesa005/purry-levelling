#include "io/SaveManager.hpp"
#include "io/FileLoader.hpp"
#include "inventory/Inventory.hpp"
#include "inventory/Equipment.hpp"
#include "shop/Shop.hpp"
#include "item/Item.hpp"
#include "unit/character/Fighter.hpp"
#include "unit/character/Mage.hpp"
#include "unit/character/Necromancer.hpp"
#include "unit/character/Berserker.hpp"
#include "unit/character/Assassin.hpp"
#include "item/Potion.hpp"
#include "item/Weapon.hpp"
#include "item/Armor.hpp"
#include "item/Pendant.hpp"
#include "dungeon/Chamber.hpp"
#include "dungeon/Dungeon.hpp"
#include "utils/inputHandler.hpp"
#include "../include/skill/SkillEffectConfig.hpp"
#include "../include/skill/SkillPath.hpp"
#include "easter-egg/EasterEgg.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <tuple>
#include <iomanip>
#include <filesystem>
#include <thread>
#include <chrono>
#include <memory>
#include <limits>
#include "globals.hpp"
#include <fstream>
#include <ctime>
#include <map>
#include <random>
#include <algorithm>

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

using namespace std;
using namespace std::chrono_literals;

Inventory<Item> playerInventory;
Equipment playerEquipment;
Shop gameShop;
vector<tuple<string, string, double>> mobLootTable;
vector<Item *> itemMasterList;
Character *playerCharacter = nullptr;
string path = "";

extern vector<SkillPath *> skillPaths;

void slowPrint(const string &text, int delay = 15)
{
    for (char c : text)
    {
        cout << c << flush;
        this_thread::sleep_for(chrono::milliseconds(delay));
    }
}

// Functions for main menu
void tampilkanMenu()
{
    cout << BOLD << CYAN << "\n🎮 ========== MAIN MENU ========== 🎮" << RESET << endl;
    cout << "1. ⚔️  Enter the Dungeon" << endl;
    cout << "2. 👤 View Your Character" << endl;
    cout << "3. 🎒 Open Inventory" << endl;
    cout << "4. 🏪 Visit the Shop" << endl;
    cout << "5. 📚 Upgrade Your Skills" << endl;
    cout << "6. 💾 Save Your Journey" << endl;
    cout << "7. 📂 Load Past Adventure" << endl;
    cout << "8. ❌ Exit the World" << endl;
    cout << CYAN << "================================\n"
         << RESET;
    cout << BOLD << "Choose your destiny (1-8): " << RESET;
}

// FUnctions for help
void tampilkanHelp()
{
    cout << "\n===== COMMAND LINE LEGEND =====\n";
    cout << left << setw(20) << "help" << ": Display command list" << endl;
    cout << left << setw(20) << "menu" << ": Show the main menu" << endl;
    cout << left << setw(20) << "simpan" << ": Save current progress" << endl;
    cout << left << setw(20) << "muat" << ": Load your legacy" << endl;
    cout << left << setw(20) << "exit/keluar" << ": Leave the realm" << endl;
    cout << "================================\n\n";
}

// Input handling and error handling
int getValidatedMenuInput()
{
    while (true)
    {
        try
        {
            tampilkanMenu();
            string input;
            cin >> input;

            if (input == "exit" || input == "keluar")
                return 7;
            if (input == "simpan")
                return 5;
            if (input == "muat")
                return 6;
            if (input == "help")
                return 9;
            if (input == "menu")
                return 10;

            if (easterEgg.checkSecretCommand(input))
            {
                easterEgg.checkAllDiscovered();
                continue;
            }

            try
            {
                int number = stoi(input);
                if (number < 1 || number > 8)
                    throw OutOfRangeInputException();
                return number;
            }
            catch (const std::invalid_argument &)
            {
                throw runtime_error("Invalid input");
            }
        }
        catch (const exception &e)
        {
            cerr << "[ERROR] " << e.what() << endl;
        }
    }
}

// Fungsi untuk mendapatkan input yes or no dari pengguna
bool getYesNoInput(const string &prompt)
{
    while (true)
    {
        cout << prompt << flush;

        string line;
        getline(cin, line);

        // Handle empty input
        if (line.empty())
        {
            cout << "[ERROR] Input tidak valid. Harap masukkan 'y' atau 'n'." << endl;
            continue;
        }

        char firstChar = line[0];
        if (firstChar == 'y' || firstChar == 'Y')
        {
            return true;
        }
        else if (firstChar == 'n' || firstChar == 'N')
        {
            return false;
        }
        else
        {
            cout << "[ERROR] Input tidak valid. Harap masukkan 'y' atau 'n'." << endl;
        }
    }
}

// Fungsi untuk save game
void prosesSimpan()
{
    cout << "> SIMPAN\nMasukkan lokasi berkas state : ";
    string path;
    cin >> path;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    try
    {
        if (!filesystem::exists(path))
        {
            throw runtime_error("Lokasi berkas tidak valid");
        }
        SaveManager::saveState(path);

        cout << "[INFO] State permainan berhasil disimpan!\n";
    }
    catch (const exception &e)
    {
        cerr << "[ERROR] " << e.what() << endl;
    }
}

void pilihKarakter()
{
    while (true)
    {
        try
        {
            cout << "Pilih karakter:\n1. Fighter\n2. Mage\n3. Necromancer\n4. Berserker\n5. Assassin\nPilihan: ";
            int p = getUserInputInt();
            if (p < 1 || p > 5)
                throw OutOfRangeInputException();

            cout << "Masukkan nama karakter: ";
            string n;
            cin >> n;

            bool isSpecialName = easterEgg.checkSpecialName(n);

            switch (p)
            {
            case 1:
                playerCharacter = new Fighter(n);
                break;
            case 2:
                playerCharacter = new Mage(n);
                break;
            case 3:
                playerCharacter = new Necromancer(n);
                break;
            case 4:
                playerCharacter = new Berserker(n);
                break;
            case 5:
                playerCharacter = new Assassin(n);
                break;
            }

            cout << "Karakter " << playerCharacter->getName() << " telah dipilih!\n";

            easterEgg.setPlayerCharacter(playerCharacter);

            if (isSpecialName)
            {
                cout << "[RECOGNIZED NAME] Sistem mengenali identitasmu...\n";
                cout << "Agent P sends his regards.\n";
                cout << "250 Gold telah diterima!\n";
                playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 250);
            }

            easterEgg.checkBirthday();

            break;
        }
        catch (const exception &e)
        {
            cerr << "[ERROR] " << e.what() << endl;
        }
    }
}

// Fungsi untuk load game
void prosesMuatAwal()
{
    while (true)
    {
        cout << "Masukkan lokasi folder berkas state : ";
        cin >> path;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Membersihkan buffer input

        try
        {
            // Periksa apakah direktori ada
            if (!filesystem::exists(path))
            {
                cout << "[ERROR] Folder tidak ada" << endl;

                // Loop untuk menanyakan y/n
                bool jawabanValid = false;
                while (!jawabanValid)
                {
                    cout << "Apakah Anda ingin memuat state? (y/n): ";
                    char jawaban;
                    cin >> jawaban;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    if (jawaban == 'y' || jawaban == 'Y')
                    {
                        jawabanValid = true;
                        // Lanjut untuk meminta folder lagi
                    }
                    else if (jawaban == 'n' || jawaban == 'N')
                    {
                        jawabanValid = true;
                        cout << "Melanjutkan dengan inisialisasi default..." << endl;
                        return; // Keluar dari fungsi
                    }
                    else
                    {
                        cout << "[ERROR] Input tidak valid. Harap masukkan 'y' atau 'n'." << endl;
                    }
                }

                continue;
            }

            // Memuat file
            FileLoader::loadItemMaster(path + "/item.txt", itemMasterList);
            FileLoader::loadShop(path + "/shop.txt", gameShop, itemMasterList);
            FileLoader::loadInventory(path + "/backpack.txt", playerInventory, itemMasterList);
            FileLoader::loadEquipment(path + "/equipment.txt", playerEquipment, itemMasterList, *playerCharacter);
            FileLoader::loadMobLoot(path + "/mobloot.txt", mobLootTable);
            slowPrint("Game dimulai!\n", 10);
            pilihKarakter(); // Meminta pemilihan karakter setelah memuat state
            return;          // Berhasil dimuat, keluar dari fungsi
        }
        catch (const exception &e)
        {
            cerr << "[ERROR] " << e.what() << endl;

            bool jawabanValid = false;
            while (!jawabanValid)
            {
                cout << "Apakah Anda ingin memuat state? (y/n): ";
                char jawaban;
                cin >> jawaban;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if (jawaban == 'y' || jawaban == 'Y')
                {
                    jawabanValid = true;
                    // Lanjut untuk meminta folder lagi
                }
                else if (jawaban == 'n' || jawaban == 'N')
                {
                    jawabanValid = true;
                    cout << "Melanjutkan dengan inisialisasi default..." << endl;
                    return; // Keluar dari fungsi
                }
                else
                {
                    cout << "[ERROR] Input tidak valid. Harap masukkan 'y' atau 'n'." << endl;
                }
            }
        }
    }
}

bool validateDungeonEntry(string rank, int characterLevel)
{
    if (rank == "S")
        return characterLevel >= 50;
    if (rank == "A")
        return characterLevel >= 35;
    if (rank == "B")
        return characterLevel >= 25;
    if (rank == "C")
        return characterLevel >= 20;
    if (rank == "D")
        return characterLevel >= 10;
    if (rank == "E")
        return characterLevel >= 0;
    if (rank == "Special")
        return true; // No level restriction
    return false;    // Unknown rank
}

// Fungsi untuk memulai dungeon dan memilih tingkat kesulitan
void mulaiDungeon()
{
    if (!playerCharacter)
    {
        cout << "[ERROR] Anda harus memilih karakter terlebih dahulu!\n";
        return;
    }

    string dungeonClass;
    cout << "Pilih Dungeon Class (Special, S, A, B, C, D, E): ";
    cin >> dungeonClass;

    if (dungeonClass != "S" && dungeonClass != "A" && dungeonClass != "B" &&
        dungeonClass != "C" && dungeonClass != "D" && dungeonClass != "E" && dungeonClass != "Special")
    {
        cout << "[ERROR] Kelas dungeon tidak valid. Menggunakan kelas E sebagai default.\n";
        dungeonClass = "E";
    }

    bool valid = validateDungeonEntry(dungeonClass, playerCharacter->getLevel());

    if (!valid)
    {
        cout << "[ERROR] Karakter Anda tidak memenuhi syarat untuk memasuki dungeon ini.\n";
        return;
    }
    else
    {
        try
        {
            Dungeon dungeon(*playerCharacter, dungeonClass);
            dungeon.startDungeon();
        }
        catch (const exception &e)
        {
            cerr << "[ERROR] " << e.what() << endl;
        }
    }
}

// FUngsi untuk melihat karakter
void lihatKarakter()
{
    if (playerCharacter)
    {
        playerCharacter->displayInfo();
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(1, 10);
        if (dis(gen) == 1)
        {
            cout << "\n[HINT] Karakter Anda sepertinya memiliki potensi tersembunyi...\n";
        }
    }
    else
        cout << "[CHARACTER] Belum memilih karakter!\n";
}

// Fungsi untuk melihat inventory
void bukaInventory()
{
    while (true)
    {
        std::string itemID;
        slowPrint("[INVENTORY] Menampilkan isi backpack dan equipment...\n", 10);
        cout << CYAN << "\n===== 🎒 INVENTORY MENU =====" << RESET << endl;
        cout << "1. 🗡️ Equip an Item" << endl;
        cout << "2. 🚫 Unequip an Item" << endl;
        cout << "3. 🛡️ View Equipment" << endl;
        cout << "4. 📦 View Backpack Inventory" << endl;
        cout << "5. 🔙 Exit Inventory" << endl;
        cout << CYAN << "==============================" << RESET << endl;
        cout << BOLD << "💡 What would you like to do? Choose: " << RESET;
        int pilihan;
        std::cin >> pilihan;
        if (pilihan == 1)
        {
            playerInventory.displayGrid();
            std::vector<Item *> equipableItems;

            std::cout << "Daftar item:\n";
            for (int row = 0; row < ROWS; ++row)
            {
                for (int col = 0; col < COLS; ++col)
                {
                    Item *item = playerInventory.getItemBackpack(row, col);
                    if (item != nullptr)
                    {
                        cout << "[" << col + 1 << "]" << "[" << item->getItemID() << "] " << item->getItemName() << " (" << item->getType() << ")" << endl;
                    }
                }
            }
            cout << "Pilih item ID yang ingin dipakai: " << endl;
            std::cin >> itemID;

            Item *selectedItem = nullptr;
            for (int row = 0; row < ROWS; ++row)
            {
                for (int col = 0; col < COLS; ++col)
                {
                    Item *item = playerInventory.getItemBackpack(row, col);
                    if (item != nullptr && item->getItemID() == itemID)
                    {
                        selectedItem = item;
                        break;
                    }
                }
                if (selectedItem != nullptr)
                    break;
            }

            if (selectedItem == nullptr)
            {
                std::cout << "Item tidak ditemukan!" << std::endl;
                continue;
            }

            std::string slot;
            std::string type = selectedItem->getType();

            if (type == "Weapon")
            {
                slot = "WEAPON";
                if (playerEquipment.getItem(slot) == nullptr)
                {
                    playerEquipment.equipItem(slot, selectedItem, *playerCharacter);
                    playerInventory.removeItem(selectedItem, 1);
                }
            }
            else if (type == "Armor")
            {
                int armor;
                cout << "=====Pilih tempat equip=====" << endl;
                cout << "1. Armot Head" << endl;
                cout << "2. Armor Body" << endl;
                cout << "3. Armor Foot" << endl;
                cin >> armor;
                if (armor == 1)
                {
                    slot = "ARMOR_HEAD";
                    if (playerEquipment.getItem(slot) == nullptr)
                    {
                        playerEquipment.equipItem(slot, selectedItem, *playerCharacter);
                        playerInventory.removeItem(selectedItem, 1);
                    }
                }
                else if (armor == 2)
                {
                    slot = "ARMOR_BODY";
                    if (playerEquipment.getItem(slot) == nullptr)
                    {
                        playerEquipment.equipItem(slot, selectedItem, *playerCharacter);
                        playerInventory.removeItem(selectedItem, 1);
                    }
                }
                else if (armor == 3)
                {

                    slot = "ARMOR_FOOT";
                    if (playerEquipment.getItem(slot) == nullptr)
                    {
                        playerEquipment.equipItem(slot, selectedItem, *playerCharacter);
                        playerInventory.removeItem(selectedItem, 1);
                    }
                }
                else
                {
                    cout << "Pilih slot yang lain";
                }
            }
            else if (type == "Pendant")
            {
                slot = "PENDANT";
                playerEquipment.equipItem(slot, selectedItem, *playerCharacter);
                playerInventory.removeItem(selectedItem, 1);
            }
            else
            {
                std::cout << "Tipe item tidak diketahui: " << type << std::endl;
                continue;
            }
        }
        else if (pilihan == 2)
        {
            playerEquipment.display();
            std::string slot;
            std::cout << "Masukkan nama slot yang ingin di-unequip (WEAPON, ARMOR_HEAD, ARMOR_BODY, ARMOR_FEET, PENDANT): ";
            std::cin >> slot;
            playerInventory.addItem(playerEquipment.getItem(slot), 1);
            playerEquipment.unequipItem(slot, *playerCharacter);
        }
        else if (pilihan == 3)
        {
            playerEquipment.display();
        }
        else if (pilihan == 4)
        {
            playerInventory.displayGrid();
        }
        else if (pilihan == 5)
        {
            break;
        }
        else
        {
            std::cout << "Pilihan tidak valid." << std::endl;
            continue;
        }
    }
}

bool isItemAvailableInShop(const string &itemName)
{
    for (auto *item : gameShop.getShopItem())
    {
        if (item && item->getItem() &&
            item->getItem()->getItemName() == itemName)
        {
            return true;
        }
    }
    return false;
}

// Fungsi untuk membuka shop
// Fungsi untuk membuka shop
// Fungsi untuk membuka shop
void bukaShop()
{
    while (true)
    {
        std::cout << YELLOW << "\n===== 🏪 WELCOME TO THE SHOP =====" << RESET << "\n";
        std::cout << "1. 💰 Buy an Item" << "\n";
        std::cout << "2. 🪙 Sell an Item" << "\n";
        std::cout << "3. 📋 View Shop Inventory" << "\n";
        std::cout << "4. 🚪 Exit Shop" << "\n";
        std::cout << YELLOW << "==================================" << RESET << "\n";

        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(1, 10);
        if (dis(gen) == 1)
        {
            easterEgg.showHint();
        }

        if (easterEgg.hasFoundAllEasterEggs())
        {
            cout << "\n[ACHIEVEMENT BONUS] All easter eggs have been discovered!\n";
            cout << "Shopkeeper: \"You have proven yourself worthy, here's your reward!\"\n";
        }
        std::cout << "Pilih menu: ";
        int pilihan;
        std::cin >> pilihan;

        if (pilihan == 4)
        {
            std::cout << "Keluar dari toko...\n";
            break;
        }
        else if (pilihan == 1)
        {

            gameShop.displayStock();
            cout << "Player Gold: " << playerCharacter->getCharacterGold() << endl;
            std::string itemID;
            int jumlah;
            std::cout << "Masukkan Item ID yang ingin dibeli: ";
            std::cin >> itemID;

            ShopItem *shopItem = nullptr;
            for (auto *item : gameShop.getShopItem())
            {
                if (item->getItem()->getItemID() == itemID)
                {
                    shopItem = item;
                    break;
                }
            }
            if (!shopItem)
            {
                std::cout << "Item tidak ditemukan di toko.\n";
                continue;
            }

            std::cout << "Masukkan jumlah yang ingin dibeli: ";
            std::cin >> jumlah;

            if (jumlah <= 0)
            {
                std::cout << "Jumlah tidak valid!\n";
                continue;
            }
            if (shopItem)
            {
                gameShop.buyItem(shopItem->getItem()->getItemID(), *playerCharacter, playerInventory, jumlah);
                cout << "Player Gold Now: " << playerCharacter->getCharacterGold() << endl;
            }
        }
        else if (pilihan == 2)
        {
            std::string itemID;
            int jumlah;
            playerInventory.displayGrid();
            bool hasItem = false;
            for (int row = 0; row < ROWS; ++row)
            {
                for (int col = 0; col < COLS; ++col)
                {
                    Item *item = playerInventory.getItemBackpack(row, col);
                    if (item != nullptr)
                    {
                        hasItem = true;
                        std::cout << "Masukkan itemI ID yang ingin dijual: ";
                        std::cin >> itemID;
                    }
                }
            }

            if (!hasItem)
            {
                std::cout << "gapunya item" << std::endl;
            }

            // Cari item dari inventory (by name)
            Item *itemToSell = nullptr;
            for (int row = 0; row < ROWS; ++row)
            {
                for (int col = 0; col < COLS; ++col)
                {
                    Item *item = playerInventory.getItemBackpack(row, col);
                    if (item && item->getItemID() == itemID)
                    {
                        itemToSell = item;
                        break;
                    }
                }
                if (itemToSell)
                    break;
            }

            if (!itemToSell)
            {
                std::cout << "Item tidak ditemukan di backpack.\n";
                continue;
            }

            std::cout << "Masukkan jumlah yang ingin dijual: ";
            std::cin >> jumlah;

            if (jumlah <= 0)
            {
                std::cout << "Jumlah tidak valid!\n";
                continue;
            }
            gameShop.sellItem(*itemToSell, *playerCharacter, playerInventory, jumlah);
        }
        else if (pilihan == 3)
        {
            gameShop.displayStock();
        }
        else
        {
            std::cout << "Pilihan tidak valid!\n";
        }
    }
}

// Fungsi untuk memilih karakter

void buatDefaultJikaBelumAda(const string &path, const string &content)
{
    if (!filesystem::exists(path))
    {
        ofstream out(path);
        out << content;
        out.close();
    }
}

// Fungsi untuk inisialisasi konfigurasi dan memeriksa file yang ada
// dan membuat file default jika belum ada
void inisialisasiConfig()
{
    filesystem::create_directory("config");

    buatDefaultJikaBelumAda("config/item.txt",
                            R"(#<Item ID> <Item Name> <Item Type> <Rarity> <Base Atk> <Effect 1> <Effect 2> <Effect 3>
    EXC Excalibur Weapon S 500 Critical_Strike - -
    DRA Dragon_Armor Armor A 200 Damage_Reduction Reflect -
    MNP Mana_Potion Potion C 0 Mana_Regeneration - -
    PHP Phoenix_Pendant Pendant B 0 Health_Regeneration - -)");

    buatDefaultJikaBelumAda("config/shop.txt",
                            R"(#<Item Name> <Item Rarity> <Base Price> <Stock>
    Excalibur S 5000 1
    Dragon_Armor A 3000 2
    Mana_Potion C 500 10
    Phoenix_Pendant B 2000 3
    Healing_Potion D 300 15
    Iron_Sword E 150 5)");

    buatDefaultJikaBelumAda("config/backpack.txt",
                            R"(#<ROW INDEX> <COL INDEX> <ITEM ID> <TOTAL STACK>)");

    buatDefaultJikaBelumAda("config/equipment.txt",
                            R"(#<SLOT> <ITEM ID>
    WEAPON -
    ARMOR_HEAD -
    ARMOR_BODY -
    ARMOR_FOOT -
    PENDANT -)");

    buatDefaultJikaBelumAda("config/mobloot.txt",
                            R"(#<Mob> <ITEM ID> <PROBABILITY>)");

    cout << "[INFO] Memeriksa file yang ada...\n";
    if (!filesystem::exists("config/item.txt"))
    {
        cerr << "[ERROR] item.txt tidak ditemukan.\n";
        return;
    }

    try
    {
        FileLoader::loadItemMaster(path + "/item.txt", itemMasterList);
        FileLoader::loadShop(path + "/shop.txt", gameShop, itemMasterList);
        FileLoader::loadInventory(path + "/backpack.txt", playerInventory, itemMasterList);
        FileLoader::loadEquipment(path + "/equipment.txt", playerEquipment, itemMasterList, *playerCharacter);
        FileLoader::loadMobLoot(path + "/mobloot.txt", mobLootTable);
        slowPrint("Game dimulai!\n", 10);
    }
    catch (const exception &e)
    {
        cerr << "[ERROR] " << e.what() << endl;
        return;
    }
}

void tampilkanLogo()
{
    cout << R"(
        ____                          _                   _ _             
       |  _ \ _   _ _ __ _ __ _   _  | |    _____   _____| (_)_ __   __ _ 
       | |_) | | | | '__| '__| | | | | |   / _ \ \ / / _ \ | | '_ \ / _` |
       |  __/| |_| | |  | |  | |_| | | |__|  __/\ V /  __/ | | | | | (_| |
       |_|    \__,_|_|  |_|   \__, | |_____\___| \_/ \___|_|_|_| |_|\__, |
                              |___/                                 |___/ 
    )" << endl;
    cout << "   Be the Hero Our World Needs or Perish in the Dungeon\n";
}

// Main game entry point
int main()
{
    tampilkanLogo();
    skillPathConfig();
    SkillPath *currSkillPath = nullptr;

    if (getYesNoInput("Apakah Anda ingin memuat state? (y/n): "))
    {
        prosesMuatAwal();
    }
    else
    {
        try
        {
            inisialisasiConfig();
            pilihKarakter();
            slowPrint("Misi dimulai!\n", 10);
        }
        catch (const runtime_error &e)
        {
            cerr << "[ERROR] " << e.what() << endl;
            return 1;
        }
    }

    if (playerCharacter->getSkills().empty())
    {
        cout << "[ERROR] Karakter tidak memiliki skill!\n";
    }
    else
    {
        for (auto &skillPath : skillPaths)
        {
            if (skillPath->getRoot()->getSkill().getName() == playerCharacter->getSkills()[0].getName())
            {
                currSkillPath = skillPath;
                break;
            }
        }
    }

    while (true)
    {
        int input = getValidatedMenuInput();
        if (input == 1)
            mulaiDungeon();
        else if (input == 2)
            lihatKarakter();
        else if (input == 3)
            bukaInventory();
        else if (input == 4)
            bukaShop();
        else if (input == 5)
        {
            if (!currSkillPath)
            {
                cout << "[ERROR] Karakter tidak memiliki skill!\n";
                continue;
            }
            currSkillPath->learnSkill(*playerCharacter);
        }
        else if (input == 6)
            prosesSimpan();
        else if (input == 7)
            cout << "[ERROR] Memuat hanya di awal.\n";
        else if (input == 8)
        {
            cout << "[EXIT] Terima kasih telah bermain!\n";
            // Random secret message on exit with easter egg hint
            random_device rd;
            mt19937 gen(rd());
            uniform_int_distribution<> dis(1, 2);
            if (dis(gen) == 1)
            {
                cout << "\n[SECRET MESSAGE] \"There's more than meets the eye...\"\n";
                cout << "\"Not everything is what it seems in this world.\"\n";
                cout << "\"The shopkeeper knows something.\"\n";
            }

            break;
        }
        else if (input == 9)
            tampilkanHelp();
        else if (input == 10)
            tampilkanMenu();
    }

    delete playerCharacter;
    return 0;
}
