#pragma once

#include <memory>
#include <string>

#include "NPC.h"     
#include "world.h"   
#include "position.h" 

class World;
class NPCFactory { 
public:
    static std::shared_ptr<NPC> create(NpcType type, const std::string& name, const Position& pos);
    
    static void saveToFile(const World& world, const std::string& path = "npc_output.txt");
    
    static void loadFromFile(World& world, const std::string& path = "npc_input.txt");

    static std::shared_ptr<NPC> create(const std::string& type_str, const std::string& name, const Position& pos);
};