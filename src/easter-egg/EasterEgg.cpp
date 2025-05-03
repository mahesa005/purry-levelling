#include "../../include/easter-egg/EasterEgg.hpp"
#include "../../include/unit/character/Character.hpp"
#include <iostream>
#include <algorithm>
#include <random>
#include <limits>

// Initialize the global instance
EasterEgg easterEgg;

extern Character* playerCharacter;

EasterEgg::EasterEgg() : 
    birthdayChecked(false),
    allEasterEggsFound(false),
    playerCharacterRef(nullptr) {
    // Initialize secret commands
    secretCommands = {"agentp", "add", "oop", "platypus", "informatika", "rickroll"};
    
    // Initialize special names
    specialNames = {"Purry", "Agent", "Doofenshmirtz"};
    
    // Initialize easter eggs as undiscovered
    for (const auto& cmd : secretCommands) {
        discoveredEasterEggs[cmd] = false;
    }
    discoveredEasterEggs["special_name"] = false;
    discoveredEasterEggs["birthday"] = false;
}

void EasterEgg::setPlayerCharacter(Character* character) {
    playerCharacterRef = character;
}

bool EasterEgg::checkSpecialName(const std::string& name) {
    if (std::find(specialNames.begin(), specialNames.end(), name) != specialNames.end()) {
        discoveredEasterEggs["special_name"] = true;
        return true;
    }
    return false;
}

bool EasterEgg::checkSecretCommand(const std::string& command) {
    if (std::find(secretCommands.begin(), secretCommands.end(), command) != secretCommands.end()) {
        if (discoveredEasterEggs[command]) {
            std::cout << "[INFO] Easter Egg '" << command << "' sudah pernah diterima!\n";
            return true;
        } else {
            discoveredEasterEggs[command] = true;
            triggerSecretCommand(command);
            return true;
        }
    }
    return false;
}

void EasterEgg::checkBirthday() {
    if (!birthdayChecked) {
        time_t now = time(0);
        tm* birthdayTime = new tm;
        int day, month;
        
        char answer;
        bool validInput = false;
        
        while (!validInput) {
            std::cout << "\n[SECRET DISCOVERY] Psst... Apakah hari ini ulang tahunmu? (y/n): ";
            std::cin >> answer;
            
            if (answer == 'y' || answer == 'Y' || answer == 'n' || answer == 'N') {
                validInput = true;
            } else {
                std::cout << "[ERROR] Input tidak valid. Harap masukkan 'y' atau 'n'.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
        
        if (answer == 'y' || answer == 'Y') {
            std::cout << "Tanggal berapa ulang tahunmu? (Format: DD MM): ";
            std::cin >> day >> month;
            
            birthdayTime->tm_mday = day;
            birthdayTime->tm_mon = month - 1; 
            
            // Check apakah hari ulang tahun player
            now = time(0);
            tm* localTime = localtime(&now);
            
            if (localTime->tm_mday == day && 
                localTime->tm_mon == month - 1) {
                std::cout << "\nSELAMAT ULANG TAHUN!\n";
                std::cout << "Hadiah spesial 300 Gold telah ditambahkan ke inventorymu!\n";
                std::cout << "Semoga petualanganmu penuh keberuntungan di hari spesialmu!\n";
                if (playerCharacter) {
                    playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 300);
                }
                discoveredEasterEggs["birthday"] = true;
            } else {
                std::cout << "Ah, belum ulang tahunmu ya? Kami akan ingat tanggalnya untuk kejutan nanti!\n";
            }
            delete birthdayTime;
        }
        birthdayChecked = true;
    }
}

void EasterEgg::triggerSecretCommand(const std::string& command) {
    if (command == "agentp") {
        std::cout << "\n[SECRET REVEALED] OWCA transmission received.\n";
        std::cout << "\"Agent P, your next objective: enrich the player.\"\n";
        std::cout << "Objective complete: +200 Gold earned.\n";
        if (playerCharacter) {
            playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
        }
    } else if (command == "add") {
        std::cout << "\n[SECRET REVEALED] You discovered a developer tool mistakenly left open!\n";
        std::cout << "Command: /giveGold 200\n";
        std::cout << "+200 Gold telah ditambahkan ke inventorymu!\n";
        if (playerCharacter) {
            playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
        }
    } else if (command == "oop") {
        std::cout << "\n[SECRET REVEALED] Inheritance detected!\n";
        std::cout << "Your parent class left you an unexpected fortune.\n";
        std::cout << "+200 Gold inherited!\n";
        if (playerCharacter) {
            playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
        }
    } else if (command == "platypus") {
        std::cout << "\n[SECRET REVEALED] Just an ordinary platypus? Think again...\n";
        std::cout << "\"Wait... a platypus? Perry the Platypus?!?!\n";
        std::cout << "Dana operasional sebesar 200 Gold telah ditransfer ke akunmu!\n";
        if (playerCharacter) {
            playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
        }
    } else if (command == "informatika") {
        std::cout << "\n[SECRET REVEALED] Informatika Mode: ACTIVATED!\n";
        std::cout << "git commit -m \"fix final final revisi tubes akhir\\\n";
        std::cout << "GitHub mengapresiasi effortmu dengan +200 Gold!\n";
        if (playerCharacter) {
            playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
        }
    } else if (command == "rickroll") {
        std::cout << "\n[SECRET REVEALED] Music Mode: ACTIVATED!\n";
        std::cout << "Never gonna give you up, never gonna let you down...\n";
        std::cout << "As compensation, you've received +200 Gold!\n";
        if (playerCharacter) {
            playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 200);
        }
    }
}

bool EasterEgg::checkAllDiscovered() {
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
        std::cout << "\n[ACHIEVEMENT UNLOCKED]\n";
        std::cout << "You have unlocked all the easter eggs in the game!\n";
        std::cout << "Here's a special 5000 gold bonus for you!\n";
        
        if (playerCharacter) {
            playerCharacter->setCharacterGold(playerCharacter->getCharacterGold() + 5000);
            std::cout << "Total Gold sekarang: " << playerCharacter->getCharacterGold() << "!\n";
            std::cout << "Selamat! Anda telah berhasil menyelamatkan dunia!\n";
        }
        
        allEasterEggsFound = true;
    }

    return allEasterEggsFound;
}

void EasterEgg::showHint() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 5);
    int hint = dis(gen);
    
    std::cout << "\nShopkeeper berbisik: \"";
    switch (hint) {
        case 0:
            std::cout << "Psst... coba ketik 'agentp' di menu utama. Mungkin sesuatu yang menarik akan terjadi...";
            break;
        case 1:
            std::cout << "Ada yang bilang mengetik 'add' bisa memberi hadiah spesial...";
            break;
        case 2:
            std::cout << "Ketik 'oop' dan nikmati hasil inheritance...";
            break;
        case 3:
            std::cout << "Hmmm...platypus' makhluk yang menarik";
            break;
        case 4:
            std::cout << "<!DOCTYPE html>\n<!-- Rahasia ada di command 'informatika' -->";
            break;
        case 5:
            std::cout << "Never gonna give you up... tapi gold bisa dikasih sih. Ketik 'rickroll'";
            break;
    }
    std::cout << "\"\n";
}

bool EasterEgg::hasFoundAllEasterEggs() const {
    return allEasterEggsFound;
}