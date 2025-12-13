#include "visitor.h"
#include "NPC.h"
#include "position.h"
#include "observer.h" 
#include <iostream>
#include <cmath>
#include <utility>

Position GetNpcPosition(const NPC& npc) {
    return { (int)npc.GetX(), (int)npc.GetY() }; 
}

bool IsClose(const std::shared_ptr<NPC>& a, const NPC& b, double range) {
    Position pos_a = GetNpcPosition(*a);
    Position pos_b = GetNpcPosition(b);
    return distance(pos_a, pos_b) <= range;
}

FightVisitor::FightVisitor(std::shared_ptr<NPC> attacker, World& w, std::shared_ptr<KillSubject> sub, double r)
    : attacker_(std::move(attacker)), world_(w), kill_subject_(std::move(sub)), radius_(r) {}

void FightVisitor::process_kill(NPC& victim) {
    KillEvent e = {
        attacker_->Name(),
        attacker_->Type(),
        victim.Name(),
        victim.Type()
    };
    
    if (kill_subject_) { 
        kill_subject_->notify(e);
    }
    
    dead_list_.insert(&victim);
}


void FightVisitor::applyKills() {
    for (NPC* victim : dead_list_) {
        world_.remove(victim); 
    }
    dead_list_.clear();
}

void FightVisitor::visit(Elf& defender) {
    if (attacker_.get() == &defender) return; 
    if (!IsClose(attacker_, defender, radius_)) return; 

    if (attacker_->Type() == NpcType::Dragon) {
        process_kill(defender);
    }
}

void FightVisitor::visit(Dragon& defender) {
    if (attacker_.get() == &defender) return;
    if (!IsClose(attacker_, defender, radius_)) return;

    if (attacker_->Type() == NpcType::Druid) {
        process_kill(defender);
    }
}

void FightVisitor::visit(Druid& defender) {
    if (attacker_.get() == &defender) return;
    if (!IsClose(attacker_, defender, radius_)) return;

    if (attacker_->Type() == NpcType::Elf) {
        process_kill(defender);
    }
}