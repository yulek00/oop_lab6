#pragma once

#include <vector>
#include <memory>
#include <set> 
#include <iostream>

#include "NPC.h"
#include "observer.h" 

class FightVisitor;

class World {
public:
    World(std::shared_ptr<KillSubject> subject, double fight_distance);

    const std::vector<std::shared_ptr<NPC>>& get_npcs() const;
    void add(std::shared_ptr<NPC> npc);
    void remove(const NPC* p); 
    void start_fight();
    void print_all() const;

private:
    std::vector<std::shared_ptr<NPC>> npcs_;
    std::set<std::string> existing_names_;
    std::shared_ptr<KillSubject> kill_subject_; 
    double fight_distance_; 
};