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
#include "EasterEgg.hpp"  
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

using namespace std;
using namespace std::chrono_literals;

Inventory<Item> playerInventory;
Equipment playerEquipment;
Shop<Item> gameShop;
vector<tuple<string, string, double>> mobLootTable;
vector<shared_ptr<Item>> itemMasterList;
Character* playerCharacter = nullptr;

void slowPrint(const string& text, int delay = 15) {
    for (char c : text) {
        cout << c << flush;
        this_thread::sleep_for(chrono::milliseconds(delay));
    }
}

// Functions for main menu 
void tampilkanMenu() {
    cout << "\n========== MENU UTAMA ==========\n";
    cout << "1. Mulai Dungeon\n";
    cout << "2. Lihat Karakter\n";
    cout << "3. Inventory\n";
    cout << "4. Shop\n";
    cout << "5. Simpan Permainan\n";
    cout << "6. Muat Permainan\n";
    cout << "7. Keluar\n";
    cout << "================================\n";
    cout << "Pilih menu (1-7): ";
}

// FUnctions for help
void tampilkanHelp() {
    cout << "\n===== DAFTAR PERINTAH CLI =====\n";
    cout << left << setw(20) << "help" << ": Menampilkan bantuan perintah CLI\n";
    cout << left << setw(20) << "menu" << ": Menampilkan menu utama\n";
    cout << left << setw(20) << "simpan" << ": Menyimpan state permainan\n";
    cout << left << setw(20) << "muat" << ": Memuat state permainan\n";
    cout << left << setw(20) << "exit/keluar" << ": Keluar dari permainan\n";
    cout << "================================\n\n";
}

// Input handling and error handling
int getValidatedMenuInput() {
    while (true) {
        try {
            tampilkanMenu();
            string input;
            cin >> input;

            if (input == "exit" || input == "keluar") return 7;
            if (input == "simpan") return 5;
            if (input == "muat") return 6;
            if (input == "help") return 8;
            if (input == "menu") return 9;
            
            if (easterEgg.checkSecretCommand(input)) {
                easterEgg.checkAllDiscovered();
                continue;
            }

            try {
                int number = stoi(input);
                if (number < 1 || number > 7) throw OutOfRangeInputException();
                return number;
            } catch (const std::invalid_argument&) {
                throw runtime_error("Invalid input");
            }
        } catch (const exception& e) {
            cerr << "[ERROR] " << e.what() << endl;
        }
    }
}

// Fungsi untuk mendapatkan input yes or no dari pengguna
bool getYesNoInput(const string& prompt) {
    while (true) {
        cout << prompt << flush;  
        
        string line;
        getline(cin, line);
        
        // Handle empty input
        if (line.empty()) {
            cout << "[ERROR] Input tidak valid. Harap masukkan 'y' atau 'n'." << endl;
            continue;
        }
        
        char firstChar = line[0];
        if (firstChar == 'y' || firstChar == 'Y') {
            return true;
        } else if (firstChar == 'n' || firstChar == 'N') {
            return false;
        } else {
            cout << "[ERROR] Input tidak valid. Harap masukkan 'y' atau 'n'." << endl;
        }
    }
}

// Fungsi untuk save game
void prosesSimpan() {
    cout << "> SIMPAN\nMasukkan lokasi berkas state : ";
    string path;
    cin >> path;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    try {
        if (!filesystem::exists(path)) {
            throw runtime_error("Lokasi berkas tidak valid");
        }
        SaveManager::saveState(path);
        
        cout << "[INFO] State permainan berhasil disimpan!\n";
    } catch (const exception& e) {
        cerr << "[ERROR] " << e.what() << endl;
    }
}

// Fungsi untuk load game
void prosesMuatAwal() {
    while (true) {
        cout << "Masukkan lokasi folder berkas state : ";
        string path;
        cin >> path;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Membersihkan buffer input
        
        try {
            // Periksa apakah direktori ada
            if (!filesystem::exists(path)) {
                cout << "[ERROR] Folder tidak ada" << endl;
                
                // Loop untuk menanyakan y/n
                bool jawabanValid = false;
                while (!jawabanValid) {
                    cout << "Apakah Anda ingin memuat state? (y/n): ";
                    char jawaban;
                    cin >> jawaban;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');  
                    
                    if (jawaban == 'y' || jawaban == 'Y') {
                        jawabanValid = true;
                        // Lanjut untuk meminta folder lagi
                    } else if (jawaban == 'n' || jawaban == 'N') {
                        jawabanValid = true;
                        cout << "Melanjutkan dengan inisialisasi default..." << endl;
                        return; // Keluar dari fungsi
                    } else {
                        cout << "[ERROR] Input tidak valid. Harap masukkan 'y' atau 'n'." << endl;
                    }
                }

                continue;
            }
            
            // Memuat file
            FileLoader::loadItemMaster(path + "/item.txt", itemMasterList);
            FileLoader::loadShop(path + "/shop.txt", gameShop);
            FileLoader::loadInventory(path + "/backpack.txt", playerInventory);
            FileLoader::loadEquipment(path + "/equipment.txt", playerEquipment);
            FileLoader::loadMobLoot(path + "/mobloot.txt", mobLootTable);
            slowPrint("Game dimulai!\n", 10);
            return; // Berhasil dimuat, keluar dari fungsi
        } catch (const exception& e) {
            cerr << "[ERROR] " << e.what() << endl;
            
            bool jawabanValid = false;
            while (!jawabanValid) {
                cout << "Apakah Anda ingin memuat state? (y/n): ";
                char jawaban;
                cin >> jawaban;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');  
                
                if (jawaban == 'y' || jawaban == 'Y') {
                    jawabanValid = true;
                    // Lanjut untuk meminta folder lagi
                } else if (jawaban == 'n' || jawaban == 'N') {
                    jawabanValid = true;
                    cout << "Melanjutkan dengan inisialisasi default..." << endl;
                    return; // Keluar dari fungsi
                } else {
                    cout << "[ERROR] Input tidak valid. Harap masukkan 'y' atau 'n'." << endl;
                }
            }
        }
    }
}

// Fungsi untuk memulai dungeon dan memilih tingkat kesulitan
void mulaiDungeon() {
    if (!playerCharacter) {
        cout << "[ERROR] Anda harus memilih karakter terlebih dahulu!\n";
        return;
    }

    string dungeonClass;
    cout << "Pilih Dungeon Class (S, A, B, C, D, E): ";
    cin >> dungeonClass;
    
    if (dungeonClass != "S" && dungeonClass != "A" && dungeonClass != "B" && 
        dungeonClass != "C" && dungeonClass != "D" && dungeonClass != "E") {
        cout << "[ERROR] Kelas dungeon tidak valid. Menggunakan kelas E sebagai default.\n";
        dungeonClass = "E";
    }

    try {
        Dungeon dungeon(*playerCharacter, dungeonClass);
        dungeon.startDungeon();
    } catch (const exception& e) {
        cerr << "[ERROR] " << e.what() << endl;
    }
}

// FUngsi untuk melihat karakter
void lihatKarakter() {
    if (playerCharacter) {
        playerCharacter->displayInfo();
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(1, 10);
        if (dis(gen) == 1) {
            cout << "\n[HINT] Karakter Anda sepertinya memiliki potensi tersembunyi...\n";
        }
    }
    else cout << "[CHARACTER] Belum memilih karakter!\n";
}

// Fungsi untuk melihat inventory
void bukaInventory() {
    slowPrint("[INVENTORY] Menampilkan isi backpack dan equipment...\n", 10);
    playerInventory.displayGrid();
    playerEquipment.display();
}

bool isItemAvailableInShop(const string& itemName) {
    for (auto* item : gameShop.getShopItem()) {
        if (item && item->getItem() && 
            item->getItem()->getItemName() == itemName) {
            return true;
        }
    }
    return false;
}

// Fungsi untuk membuka shop
void bukaShop() {
    cout << "\n========== SHOP ==========" << endl;
    gameShop.displayStock();
    playerInventory.displayGrid();
    playerEquipment.display();
    
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 4); 
    if (dis(gen) == 1) {
        easterEgg.showHint();
    }

    if (easterEgg.hasFoundAllEasterEggs()) {
        cout << "\n[ACHIEVEMENT BONUS] All easter eggs have been discovered!\n";
        cout << "Shopkeeper: \"You have proven yourself worthy, here's your reward!\"\n";
    }

    if (getYesNoInput("\n[SHOP] Ingin membeli item dari toko? (y/n): ")) {
        while (true) {
            string namaItem;
            cout << "Masukkan nama item yang ingin dibeli: ";
            cin >> namaItem;

            if (!isItemAvailableInShop(namaItem)) {
                cout << "Item '" << namaItem << "' tidak tersedia di toko." << endl;
                if (!getYesNoInput("Ingin mencoba membeli item lain? (y/n): ")) break;
                continue;
            }

            int stockAmount = 1;
            
            try {
                gameShop.buyItem(namaItem, *playerCharacter, playerInventory, stockAmount);
                if (!getYesNoInput("Ingin membeli item lain? (y/n): ")) break;
            } catch (const exception& e) {
                cerr << "[ERROR] " << e.what() << endl;
                if (!getYesNoInput("Ingin mencoba membeli item lain? (y/n): ")) break;
            }
        }
    }
    
    if (getYesNoInput("\n[SHOP] Ingin menjual item? (y/n): ")) {
        playerInventory.displayGrid();
        playerEquipment.display();
        
        while (true) {
            int r, c;
            
            cout << "Masukkan slot item (row col): ";
            try {
                string input;
                cin >> r >> c;
                
                if (r < 0 || r >= ROWS || c < 0 || c >= COLS) {
                    throw OutOfRangeInputException();
                }
                
                Item* item = playerInventory.getItemBackpack(r, c);
                if (item != nullptr) {
                    int stockAmount = 1;
                    gameShop.sellItem(*item, *playerCharacter, playerInventory, stockAmount);
                    if (!getYesNoInput("Ingin menjual item lain? (y/n): ")) break;
                } else {
                    cout << "[SHOP] Slot kosong!\n";
                    if (!getYesNoInput("Ingin mencoba slot lain? (y/n): ")) break;
                }
            } catch (const exception& e) {
                cerr << "[ERROR] " << e.what() << endl;
                if (!getYesNoInput("Ingin mencoba lagi? (y/n): ")) break;
            }
        }
    }
}

// Fungsi untuk memilih karakter
void pilihKarakter() {
    while (true) {
        try {
            cout << "Pilih karakter:\n1. Fighter\n2. Mage\n3. Necromancer\n4. Berserker\n5. Assassin\nPilihan: ";
            int p = getUserInputInt();
            if (p < 1 || p > 5) throw OutOfRangeInputException();

            cout << "Masukkan nama karakter: ";
            string n;
            cin >> n;
            
            bool isSpecialName = easterEgg.checkSpecialName(n);

            switch (p) {
                case 1: playerCharacter = new Fighter(n); break;
                case 2: playerCharacter = new Mage(n); break;
                case 3: playerCharacter = new Necromancer(n); break;
                case 4: playerCharacter = new Berserker(n); break;
                case 5: playerCharacter = new Assassin(n); break;
            }

            cout << "Karakter " << playerCharacter->getName() << " telah dipilih!\n";
            
            easterEgg.setPlayerCharacter(playerCharacter);
            
            if (isSpecialName) {
                cout << "[RECOGNIZED NAME] Sistem mengenali identitasmu...\n";
                cout << "Agent P sends his regards.\n";
                cout << "250 Gold telah diterima!\n";
                playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 250);
            }
            
            easterEgg.checkBirthday();
            
            break;
        } catch (const exception& e) {
            cerr << "[ERROR] " << e.what() << endl;
        }
    }
}

void buatDefaultJikaBelumAda(const string& path, const string& content) {
    if (!filesystem::exists(path)) {
        ofstream out(path);
        out << content;
        out.close();
    }
}

// Fungsi untuk inisialisasi konfigurasi dan memeriksa file yang ada
// dan membuat file default jika belum ada
void inisialisasiConfig() {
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
    if (!filesystem::exists("config/item.txt")) {
        cerr << "[ERROR] item.txt tidak ditemukan.\n";
        return;
    }

    try {
        FileLoader::loadItemMaster("config/item.txt", itemMasterList);
        FileLoader::loadShop("config/shop.txt", gameShop);
        FileLoader::loadInventory("config/backpack.txt", playerInventory);
        FileLoader::loadEquipment("config/equipment.txt", playerEquipment);
        FileLoader::loadMobLoot("config/mobloot.txt", mobLootTable);
        slowPrint("Game dimulai!\n", 10);
    } catch (const exception& e) {
        cerr << "[ERROR] " << e.what() << endl;
        return;
    }
}

void tampilkanLogo() {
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

// // Main game entry point
int main() {
    tampilkanLogo();

    if (getYesNoInput("Apakah Anda ingin memuat state? (y/n): ")) {
        prosesMuatAwal();
    } else {
        try {
            inisialisasiConfig(); 
            pilihKarakter();      
            slowPrint("Misi dimulai!\n", 10);
        } catch (const runtime_error& e) {
            cerr << "[ERROR] " << e.what() << endl;
            return 1; 
        }
    }

    while (true) {
        int input = getValidatedMenuInput();
        if (input == 1) mulaiDungeon();
        else if (input == 2) lihatKarakter();
        else if (input == 3) bukaInventory();
        else if (input == 4) bukaShop();
        else if (input == 5) prosesSimpan();
        else if (input == 6) cout << "[ERROR] Memuat hanya di awal.\n";
        else if (input == 7) {
            cout << "[EXIT] Terima kasih telah bermain!\n";
             // Random secret message on exit with easter egg hint
            random_device rd;
            mt19937 gen(rd());
            uniform_int_distribution<> dis(1, 2);
            if (dis(gen) == 1) {
                cout << "\n[SECRET MESSAGE] \"There's more than meets the eye...\"\n";
                cout << "\"Not everything is what it seems in this world.\"\n";
                cout << "\"The shopkeeper knows something.\"\n";
            }
            
            break;
        } else if (input == 8) tampilkanHelp();
        else if (input == 9) tampilkanMenu();
    }

    delete playerCharacter;
    return 0;
}