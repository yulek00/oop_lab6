#include "observer.h"
#include <iostream>
#include <fstream>
#include <string>

extern std::string NpcTypeToString(NpcType type);

void ConsoleObserver::onKill(const KillEvent& e) {
    std::cout << NpcTypeToString(e.killerType) << " \""
              << e.killerName << "\" killed "
              << NpcTypeToString(e.victimType) << " \""
              << e.victimName << "\"\n";
}

FileObserver::FileObserver(const std::string& path): path_(path) {}

FileObserver::~FileObserver() {}

void FileObserver::onKill(const KillEvent& e) {
    std::ofstream out(path_, std::ios::app); 
    
    if (!out.is_open()) {
        std::cerr << "ERROR: Failed to open log file for writing: " << path_ << std::endl;
        return;
    }

    out << NpcTypeToString(e.killerType) << " \""
        << e.killerName << "\" killed "
        << NpcTypeToString(e.victimType) << " \""
        << e.victimName << "\"\n";
}