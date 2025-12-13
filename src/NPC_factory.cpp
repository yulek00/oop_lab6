#include "NPC_factory.h"
#include "NPC.h"
#include "world.h"
#include "position.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <utility>

extern std::string NpcTypeToString(NpcType type);

static NpcType typeFromString(const std::string& type_str) {
    if (type_str == "Elf") return NpcType::Elf;
    if (type_str == "Dragon") return NpcType::Dragon;
    if (type_str == "Druid") return NpcType::Druid;
    throw std::runtime_error("Unknown NPC type string: " + type_str);
}

std::shared_ptr<NPC> NPCFactory::create(NpcType type, const std::string& name, const Position& pos) {
    if (name.empty()) {
        throw std::invalid_argument("NPC name cannot be empty");
    }
    if (!pos.isValid()) {
        std::ostringstream oss;
        oss << "Position (" << pos.x << ", " << pos.y << ") out of bounds [0-500]";
        throw std::runtime_error(oss.str());
    }
    switch (type) {
        case NpcType::Elf:
            return std::make_shared<Elf>(pos.x, pos.y, name);
        case NpcType::Dragon:
            return std::make_shared<Dragon>(pos.x, pos.y, name);
        case NpcType::Druid:
            return std::make_shared<Druid>(pos.x, pos.y, name);
        default:
            throw std::runtime_error("Failed to create NPC: unknown NpcType");
    }
}

std::shared_ptr<NPC> NPCFactory::create(const std::string& type_str, const std::string& name, const Position& pos) {
    if (!pos.isValid()) {
        std::ostringstream oss;
        oss << "Position (" << pos.x << ", " << pos.y << ") out of bounds [0-500]";
        throw std::runtime_error(oss.str());
    }
    NpcType type = typeFromString(type_str);
    return create(type, name, pos);
}

void NPCFactory::saveToFile(const World& world, const std::string& path) {
    std::ofstream out(path);
    if (!out.is_open()) {
        throw std::runtime_error("Cannot open file for writing: " + path);
    }
    for (const auto& npc : world.get_npcs()) {
        double x = npc->GetX();
        double y = npc->GetY();
        
        out << NpcTypeToString(npc->Type()) << ' '
            << npc->Name() << ' '
            << (int)x << ' ' << (int)y << '\n';
    }
    std::cout << "INFO: World successfully saved to " << path << std::endl;
}

void NPCFactory::loadFromFile(World& world, const std::string& path) {
    std::ifstream in(path);
    if (!in.is_open()) {
        throw std::runtime_error("Cannot open file for reading: " + path);
    }

    std::string typeStr;
    std::string name;
    int x = 0;
    int y = 0;

    int line_num = 0;
    while (in >> typeStr >> name >> x >> y) {
        line_num++;
        try {
            Position pos{ x, y };
            world.add(create(typeStr, name, pos));
            std::cout << "INFO: Loaded " << typeStr << " '" << name 
                      << "' at (" << x << "," << y << ")" << std::endl;
        } catch (const std::runtime_error& e) {
            std::cerr << "WARNING at line " << line_num << ": " 
                      << e.what() << " - skipped." << std::endl;
        }
    }

    std::cout << "INFO: World successfully loaded from " << path << std::endl;
}