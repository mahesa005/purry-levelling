#pragma once

#include <string>
#include <vector>
#include <map>
#include <chrono>
#include <ctime>

class Character;

class EasterEgg {
private:
    std::map<std::string, bool> discoveredEasterEggs;
    
    // List of valid secret commands
    std::vector<std::string> secretCommands;
    
    // List of special character names
    std::vector<std::string> specialNames;
    
    // Flags to track easter egg state
    bool birthdayChecked;
    bool allEasterEggsFound;

    Character* playerCharacterRef;

    void triggerSecretCommand(const std::string& command);

public:
    EasterEgg();
 
    void setPlayerCharacter(Character* character);

    bool checkSpecialName(const std::string& name);
 
    bool checkSecretCommand(const std::string& command);

    void checkBirthday();

    bool checkAllDiscovered();

    void showHint();

    bool hasFoundAllEasterEggs() const;
};

extern EasterEgg easterEgg;