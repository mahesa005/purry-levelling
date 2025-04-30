#ifndef SAVEMANAGER_HPP
#define SAVEMANAGER_HPP

#include <string>

class SaveManager {
public:
    static void saveState(const std::string& directoryPath);
    static void loadState(const std::string& directoryPath);
};

#endif
