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

Inventory playerInventory;
Equipment playerEquipment;
Shop<Item> gameShop;
vector<tuple<string, string, double>> mobLootTable;
vector<shared_ptr<Item>> itemMasterList;
Character* playerCharacter = nullptr;

// Easter Egg System
class EasterEggSystem {
private:
    map<string, bool> discoveredEasterEggs;
    vector<string> secretCommands = {"agentp", "add", "oop", "platypus", "informatika", "rickroll"};
    vector<string> specialNames = {"Purry", "Agent", "Doofenshmirtz"};
    bool birthdayChecked = false;
    bool allEasterEggsFound = false;

public:
    EasterEggSystem() {
        //Initialize eastereggs as undiscovered
        for (const auto& cmd : secretCommands) {
            discoveredEasterEggs[cmd] = false;
        }
        discoveredEasterEggs["special_name"] = false;
        discoveredEasterEggs["birthday"] = false;
    }

    bool checkSpecialName(const string& name) {
        if (find(specialNames.begin(), specialNames.end(), name) != specialNames.end()) {
            discoveredEasterEggs["special_name"] = true;
            return true;
        }
        return false;
    }

    bool checkSecretCommand(const string& command) {
        if (find(secretCommands.begin(), secretCommands.end(), command) != secretCommands.end()) {
            if (discoveredEasterEggs[command]) {
                cout << "[INFO] Easter Egg '" << command << "' sudah pernah diterima!\n";
                return true;
            } else {
                discoveredEasterEggs[command] = true;
                triggerSecretCommand(command);
                return true;
            }
        }
        return false;
    }    

    void checkBirthday() {
        if (!birthdayChecked) {
            time_t now = time(0);
            tm* birthdayTime = new tm;
            int day, month;
            
            char answer;
            bool validInput = false;
            
            while (!validInput) {
                cout << "\n[SECRET DISCOVERY] Psst... Apakah hari ini ulang tahunmu? (y/n): ";
                cin >> answer;
                
                if (answer == 'y' || answer == 'Y' || answer == 'n' || answer == 'N') {
                    validInput = true;
                } else {
                    cout << "[ERROR] Input tidak valid. Harap masukkan 'y' atau 'n'.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
            }
            
            if (answer == 'y' || answer == 'Y') {
                cout << "Tanggal berapa ulang tahunmu? (Format: DD MM): ";
                cin >> day >> month;
                
                birthdayTime->tm_mday = day;
                birthdayTime->tm_mon = month - 1; 
                
                // Check apakah hari ulang tahun player
                now = time(0);
                tm* localTime = localtime(&now);
                
                if (localTime->tm_mday == day && 
                    localTime->tm_mon == month - 1) {
                    cout << "\nSELAMAT ULANG TAHUN!\n";
                    cout << "Hadiah spesial 300 Gold telah ditambahkan ke inventorymu!\n";
                    cout << "Semoga petualanganmu penuh keberuntungan di hari spesialmu!\n";
                    if (playerCharacter) {
                        playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 300);
                    }
                    discoveredEasterEggs["birthday"] = true;
                } else {
                    cout << "Ah, belum ulang tahunmu ya? Kami akan ingat tanggalnya untuk kejutan nanti!\n";
                }
                delete birthdayTime;
            }
            birthdayChecked = true;
        }
    }

    void triggerSecretCommand(const string& command) {
        if (command == "agentp") {
            cout << "\n[SECRET REVEALED] OWCA transmission received.\n";
            cout << "\"Agent P, your next objective: enrich the player.\"\n";
            cout << "Objective complete: +200 Gold earned.\n";
            if (playerCharacter) {
                playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
            }
        } else if (command == "add") {
            cout << "\n[SECRET REVEALED] You discovered a developer tool mistakenly left open!\n";
            cout << "Command: /giveGold 200\n";
            cout << "+200 Gold telah ditambahkan ke inventorymu!\n";
            if (playerCharacter) {
                playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
            }
        } else if (command == "oop") {
            cout << "\n[SECRET REVEALED] Inheritance detected!\n";
            cout << "Your parent class left you an unexpected fortune.\n";
            cout << "+200 Gold inherited!\n";
            if (playerCharacter) {
                playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
            }
        } else if (command == "platypus") {
            cout << "\n[SECRET REVEALED] Just an ordinary platypus? Think again...\n";
            cout << "\"Wait... a platypus? Perry the Platypus?!?!\n";
            cout << "Dana operasional sebesar 200 Gold telah ditransfer ke akunmu!\n";
            if (playerCharacter) {
                playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
            }
        } else if (command == "informatika") {
            cout << "\n[SECRET REVEALED] Informatika Mode: ACTIVATED!\n";
            cout << "git commit -m \"fix final final revisi tubes akhir\\n";
            cout << "GitHub mengapresiasi effortmu dengan +200 Gold!\n";
            if (playerCharacter) {
                playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
            }
        } else if (command == "rickroll") {
            cout << "\n[SECRET REVEALED] Music Mode: ACTIVATED!\n";
            cout << "Never gonna give you up, never gonna let you down...\n";
            cout << "As compensation, you've received +200 Gold!\n";
            if (playerCharacter) {
                playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
            }
        }
    }

    bool checkAllDiscovered() {
        if (allEasterEggsFound) return true;

        // Check apakah semua easter egg sudah ditemukan
        bool allCommandsDiscovered = true;
        for (const auto& cmd : secretCommands) {
            if (!discoveredEasterEggs[cmd]) {
                allCommandsDiscovered = false;
                break;
            }
        }
        
        bool hasSpecialName = discoveredEasterEggs["special_name"];

        if (allCommandsDiscovered && hasSpecialName) {
            cout << "\n[ACHIEVEMENT UNLOCKED]\n";
            cout << "You have unlocked all the easter eggs in the game!\n";
            cout << "Here's a special 5000 gold bonus for you!\n";
            
            if (playerCharacter) {
                playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 5000);
                cout << "Total Gold sekarang: " << playerCharacter->getCharacterGold() << "!\n";
                cout << "Selamat! Anda telah berhasil menyelamatkan dunia!\n";
            }
            
            allEasterEggsFound = true;
        }

        return allEasterEggsFound;
    }

    void showHint() {
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(0, 5);
        int hint = dis(gen);
        
        cout << "\nShopkeeper berbisik: \"";
        switch (hint) {
            case 0:
                cout << "Psst... coba ketik 'agentp' di menu utama. Mungkin sesuatu yang menarik akan terjadi...";
                break;
            case 1:
                cout << "Ada yang bilang mengetik 'add' bisa memberi hadiah spesial...";
                break;
            case 2:
                cout << "Ketik 'oop' dan nikmati hasil inheritance...";
                break;
            case 3:
                cout << "Hmmm...platypus' makhluk yang menarik";
                break;
            case 4:
                cout << "<!DOCTYPE html>\n<!-- Rahasia ada di command 'informatika' -->";
                break;
            case 5:
                cout << "Never gonna give you up... tapi gold bisa dikasih sih. Ketik 'rickroll'";
                break;
        }
        cout << "\"\n";
    }
    
    bool hasFoundAllEasterEggs() const {
        return allEasterEggsFound;
    }
};

EasterEggSystem easterEggSystem;

void slowPrint(const string& text, int delay = 15) {
    for (char c : text) {
        cout << c << flush;
        this_thread::sleep_for(chrono::milliseconds(delay));
    }
}

// Fungsi untuk menampilkan menu utama permainan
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

void tampilkanHelp() {
    cout << "\n===== DAFTAR PERINTAH CLI =====\n";
    cout << left << setw(20) << "help" << ": Menampilkan bantuan perintah CLI\n";
    cout << left << setw(20) << "menu" << ": Menampilkan menu utama\n";
    cout << left << setw(20) << "simpan" << ": Menyimpan state permainan\n";
    cout << left << setw(20) << "muat" << ": Memuat state permainan\n";
    cout << left << setw(20) << "exit/keluar" << ": Keluar dari permainan\n";
    cout << "================================\n\n";
}

// Fungsi untuk mengambil input validasi menu dari pengguna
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
            
            // Periksa untuk easter egg commands
            if (easterEggSystem.checkSecretCommand(input)) {
                easterEggSystem.checkAllDiscovered();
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

bool getYesNoInput(const string& prompt) {
    char answer;
    while (true) {
        cout << prompt;
        cin >> answer;
        if (answer == 'y' || answer == 'Y') return true;
        if (answer == 'n' || answer == 'N') return false;
        cout << "[ERROR] Input tidak valid. Harap masukkan 'y' atau 'n'.\n";
    }
}

// Fungsi untuk menyimpan permainan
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

// Fungsi untuk memuat permainan awal dari file
void prosesMuatAwal() {
    while (true) {
        cout << "> MUAT\nMasukkan lokasi folder berkas state : ";
        string path;
        cin >> path;
        try {
            FileLoader::loadItemMaster(path + "/item.txt", itemMasterList);
            FileLoader::loadShop(path + "/shop.txt", gameShop);
            FileLoader::loadInventory(path + "/backpack.txt", playerInventory);
            FileLoader::loadEquipment(path + "/equipment.txt", playerEquipment);
            FileLoader::loadMobLoot(path + "/mobloot.txt", mobLootTable);
            slowPrint("// game dimulai\n", 10);
            break;
        } catch (const exception& e) {
            cerr << "[ERROR] " << e.what() << endl;
            if (!getYesNoInput("[ERROR] Ingin mencoba lagi? (y/n): ")) break;
        }
    }
}

// Fungsi untuk mulai dungeon
void mulaiDungeon() {
    if (!playerCharacter) {
        cout << "[ERROR] Anda harus memilih karakter terlebih dahulu!\n";
        return;
    }

    // Meminta player memilih dungeon class sebelum mulai
    string dungeonClass;
    cout << "Pilih Dungeon Class (S, A, B, C, D, E): ";
    cin >> dungeonClass;
    
    // Validate dungeon class input
    if (dungeonClass != "S" && dungeonClass != "A" && dungeonClass != "B" && 
        dungeonClass != "C" && dungeonClass != "D" && dungeonClass != "E") {
        cout << "[ERROR] Kelas dungeon tidak valid. Menggunakan kelas E sebagai default.\n";
        dungeonClass = "E";
    }

    try {
        // Create dungeon with player character and selected class
        Dungeon dungeon(*playerCharacter, dungeonClass);
        dungeon.startDungeon();
    } catch (const exception& e) {
        cerr << "[ERROR] " << e.what() << endl;
    }
}

// Fungsi untuk melihat karakter yang dipilih oleh pemain
void lihatKarakter() {
    if (playerCharacter) {
        playerCharacter->displayInfo();
        // Random chance to show a hint about easter eggs
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(1, 10);
        if (dis(gen) == 1) {
            cout << "\n[HINT] Karakter Anda sepertinya memiliki potensi tersembunyi...\n";
        }
    }
    else cout << "[CHARACTER] Belum memilih karakter!\n";
}

// Fungsi untuk membuka dan menampilkan inventory
void bukaInventory() {
    slowPrint("[INVENTORY] Menampilkan isi backpack dan equipment...\n", 10);
    playerInventory.displayGrid();
    playerInventory.displayEquipped();
}

// Fungsi untuk membuka toko dan melakukan transaksi
void bukaShop() {
    cout << "\n========== SHOP ==========" << endl;
    gameShop.displayStock();
    playerInventory.displayGrid();
    playerInventory.displayEquipped();
    
    // Random chance untuk shopkeeper memberikan hint
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 3);
    if (dis(gen) == 1) {
        easterEggSystem.showHint();
    }

    // Jika pemain telah menemukan semua easter eggs
    if (easterEggSystem.hasFoundAllEasterEggs()) {
        cout << "\n[ACHIEVEMENT BONUS] All easter eggs have been discovered!\n";
        cout << "Shopkeeper: \"You have proven yourself worthy, here's your reward!\"\n";
    }

    // Jika pemain ingin membeli item
    if (getYesNoInput("\n[SHOP] Ingin membeli item dari toko? (y/n): ")) {
        while (true) {
            try {
                string namaItem;
                cout << "Masukkan nama item yang ingin dibeli: ";
                cin >> namaItem;

                double gold = playerCharacter->getCharacterGold();
                auto item = gameShop.buyItem(namaItem, gold);
                if (!item) throw runtime_error("Pembelian gagal: item tidak ditemukan atau uang tidak cukup");

                playerCharacter->setCharacterGold(gold);

                bool berhasil = false;
                for (int i = 0; i < Inventory::getRowCount() && !berhasil; ++i) {
                    for (int j = 0; j < Inventory::getColCount(); ++j) {
                        if (playerInventory.addItem(move(item), i, j)) {
                            berhasil = true;
                            cout << "[SHOP] Item masuk ke slot (" << i << "," << j << ")\n";
                            break;
                        }
                    }
                }

                if (!berhasil) throw runtime_error("Slot penuh! Item tidak bisa disimpan.");
                break;
            } catch (const exception& e) {
                cerr << "[ERROR] " << e.what() << endl;
                if (!getYesNoInput("Ingin mencoba membeli item lain? (y/n): ")) break;
            }
        }
    }
    // Jika pemain ingin menjual item
    if (getYesNoInput("\n[SHOP] Ingin menjual item? (y/n): ")) {
        playerInventory.displayGrid();
        playerInventory.displayEquipped();
        int r, c;
        while (true) {
            try {
                cout << "Masukkan slot item (row col): ";
                r = getUserInputInt();
                c = getUserInputInt();
                if (r < 0 || r >= Inventory::getRowCount() || c < 0 || c >= Inventory::getColCount()) {
                    throw OutOfRangeInputException();
                }
                break;
            } catch (const exception& e) {
                cerr << "[ERROR] " << e.what() << endl;
            }
        }

        string id = playerInventory.getItemIDAt(r, c);
        if (!id.empty()) {
            auto item = Inventory::createItemFromID(id);
            playerInventory.removeItem(r, c, 1);
            double gold = playerCharacter->getCharacterGold();
            gameShop.sellItem(move(item), gold);
            playerCharacter->setCharacterGold(gold);
        } else cout << "[SHOP] Slot kosong!\n";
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
            
            // Periksa nama spesial untuk easter egg
            bool isSpecialName = easterEggSystem.checkSpecialName(n);

            switch (p) {
                case 1: playerCharacter = new Fighter(n); break;
                case 2: playerCharacter = new Mage(n); break;
                case 3: playerCharacter = new Necromancer(n); break;
                case 4: playerCharacter = new Berserker(n); break;
                case 5: playerCharacter = new Assassin(n); break;
            }

            cout << "Karakter " << playerCharacter->getName() << " telah dipilih!\n";
            
            // Jika nama karakter spesial, berikan bonus
            if (isSpecialName) {
                cout << "[RECOGNIZED NAME] Sistem mengenali identitasmu...\n";
                cout << "Agent P sends his regards.\n";
                cout << "250 Gold telah diterima!\n";
                playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 250);
            }
            
            // Periksa ulang tahun untuk bonus
            easterEggSystem.checkBirthday();
            
            break;
        } catch (const exception& e) {
            cerr << "[ERROR] " << e.what() << endl;
        }
    }
}

// Fungsi untuk inisialisasi file konfigurasi jika belum ada
void buatDefaultJikaBelumAda(const string& path, const string& content) {
    if (!filesystem::exists(path)) {
        ofstream out(path);
        out << content;
        out.close();
    }
}

void inisialisasiConfig() {
    filesystem::create_directory("config");

    // Buat file default item.txt jika belum ada
    buatDefaultJikaBelumAda("config/item.txt", 
    R"(#<Item ID> <Item Name> <Item Type> <Rarity> <Base Atk> <Effect 1> <Effect 2> <Effect 3>
    EXC Excalibur Weapon S 500 Critical_Strike - -
    DRA Dragon_Armor Armor A 200 Damage_Reduction Reflect -
    MNP Mana_Potion Potion C 0 Mana_Regeneration - -
    PHP Phoenix_Pendant Pendant B 0 Health_Regeneration - -)");

    // Buat file default shop.txt jika belum ada
    buatDefaultJikaBelumAda("config/shop.txt", 
    R"(#<Item Name> <Item Rarity> <Base Price> <Stock>
    Excalibur S 5000 1
    Dragon_Armor A 3000 2
    Mana_Potion C 500 10
    Phoenix_Pendant B 2000 3
    Healing_Potion D 300 15
    Iron_Sword E 150 5)");

    // Buat file default backpack.txt jika belum ada
    buatDefaultJikaBelumAda("config/backpack.txt", 
    R"(#<ROW INDEX> <COL INDEX> <ITEM ID> <TOTAL STACK>)");

    // Buat file default equipment.txt jika belum ada
    buatDefaultJikaBelumAda("config/equipment.txt", 
    R"(#<SLOT> <ITEM ID>
    WEAPON -
    ARMOR_HEAD -
    ARMOR_BODY -
    ARMOR_FOOT -
    PENDANT -)");

    // Buat file default mobloot.txt jika belum ada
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
        slowPrint("Game dimulai\n", 10);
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
            
            // Random generator clue easter egg saat keluar game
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