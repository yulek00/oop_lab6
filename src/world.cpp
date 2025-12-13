#include "world.h"
#include "visitor.h"
#include "observer.h"
#include "position.h"
#include <algorithm>
#include <iostream>
#include <set>
#include <utility>

World::World(std::shared_ptr<KillSubject> subject, double fight_distance)
    : kill_subject_(std::move(subject)), 
      fight_distance_(fight_distance),
      existing_names_() {
    if (fight_distance_ < 0) {
        throw std::invalid_argument("Fight distance cannot be negative");
    }
}

void World::add(std::shared_ptr<NPC> npc) {
    std::string name = npc->Name(); 
    if (existing_names_.find(name) != existing_names_.end()) {
        throw std::runtime_error("NPC with name '" + name + "' already exists");
    }
    npcs_.push_back(std::move(npc));
    existing_names_.insert(name);
}

void World::remove(const NPC* p) {
    if (!p) return;
    
    for (auto it = npcs_.begin(); it != npcs_.end(); ++it) {
        if (it->get() == p) {
            std::string name = (*it)->Name();
            existing_names_.erase(name);
            npcs_.erase(it);
            return; 
        }
    }
}

const std::vector<std::shared_ptr<NPC>>& World::get_npcs() const {
    return npcs_;
}

void World::print_all() const {
    std::cout << "CURRENT WORLD STATE (" << npcs_.size() << " NPCs):\n";
    for (const auto& n : npcs_) {
        n->print(); 
    }
}


void World::start_fight() {
    std::cout << "\nStarting fight cycle.\n";
    
    std::set<NPC*> all_dead; 

    for (size_t i = 0; i < npcs_.size(); ++i) {
        if (all_dead.count(npcs_[i].get())) continue;
        
        const auto& attacker = npcs_[i];
        
        FightVisitor visitor(attacker, *this, kill_subject_, fight_distance_);

        for (const auto& defender : npcs_) {
            if (attacker.get() == defender.get() || all_dead.count(defender.get())) continue;
            
            defender->Accept(visitor);
        }
        
        for (NPC* dead_ptr : visitor.dead_list_) {
            all_dead.insert(dead_ptr);
        }
    }

    size_t kills = all_dead.size();
    if (kills > 0) {
        std::cout << kills << " kills processed.\n";
        for (NPC* dead_ptr : all_dead) {
            remove(dead_ptr);
        }
    } else {
        std::cout << "No kills.\n";
    }
    std::cout << "Ending fight cycle.\n";
}