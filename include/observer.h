#pragma once

#include <string>
#include <vector>
#include <memory>
#include <fstream>
#include <iostream>

#include "NPC.h"

struct KillEvent {
    std::string killerName;
    NpcType     killerType;
    std::string victimName;
    NpcType     victimType;
};

class Observer {
public:
    virtual ~Observer() = default;

    virtual void onKill(const KillEvent& e) = 0;
};

class ConsoleObserver : public Observer {
public:
    void onKill(const KillEvent& e) override;
};

class FileObserver : public Observer {
public:
    explicit FileObserver(const std::string& path = "log.txt");
    void onKill(const KillEvent& e) override;
    
    ~FileObserver();

private:
    std::string path_;
    std::ofstream file_stream_;
};

class KillSubject {
public:
    void addObserver(std::shared_ptr<Observer> obs) {
        observers_.push_back(std::move(obs));
    }
    
    void notify(const KillEvent& e) {
        for (auto& o : observers_)
            o->onKill(e);
    }

private:
    std::vector<std::shared_ptr<Observer>> observers_;
};