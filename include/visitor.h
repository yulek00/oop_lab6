#pragma once

#include <set>
#include <memory>
#include "world.h"   
#include "NPC.h"     
#include "observer.h"
#include "position.h"

class Elf;
class Dragon;
class Druid;

class World;
class Observer;


class Visitor {
public:
    virtual void visit(Elf& defender) = 0;
    virtual void visit(Dragon& defender) = 0;
    virtual void visit(Druid& defender) = 0;

    virtual ~Visitor() = default;
};

class FightVisitor : public Visitor {
public:
    FightVisitor(std::shared_ptr<NPC> attacker, World& w, std::shared_ptr<KillSubject> sub, double r);

    void applyKills(); 

    void visit(Elf& defender) override;
    void visit(Dragon& defender) override;
    void visit(Druid& defender) override;

    std::set<NPC*> dead_list_;

private:
    std::shared_ptr<NPC> attacker_;         
    World& world_;                          
    std::shared_ptr<KillSubject> kill_subject_; 
    double radius_;
    void process_kill(NPC& victim);
};