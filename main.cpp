#include <iostream>
#include <memory>
#include <stdexcept>

#include "world.h"
#include "NPC_factory.h"
#include "observer.h"
#include "position.h"
#include "NPC.h"

int main() {
    auto kill_subject = std::make_shared<KillSubject>();
    auto consoleObs = std::make_shared<ConsoleObserver>();
    auto fileObs = std::make_shared<FileObserver>("simulation_log.txt");
    
    kill_subject->addObserver(consoleObs);
    kill_subject->addObserver(fileObs);

    const double ATTACK_RADIUS = 10.0;
   
    World world(kill_subject, ATTACK_RADIUS);

    try {
        std::cout << "--- Initializing World ---\n";

        try {
            world.add(NPCFactory::create(NpcType::Elf, "InvalidPos", {-10, 600}));
        } catch (const std::exception& e) {
            std::cerr << "CAUGHT: " << e.what() << std::endl;
        }
        
        world.add(NPCFactory::create(NpcType::Dragon, "Ignis", {10, 10}));
        try {
            world.add(NPCFactory::create(NpcType::Druid, "Ignis", {30, 30}));
        } catch (const std::exception& e) {
            std::cerr << "CAUGHT: " << e.what() << std::endl;
        }
        
        world.add(NPCFactory::create(NpcType::Elf, "Archer", {15, 15}));
        world.add(NPCFactory::create(NpcType::Druid, "Grotto", {20, 20}));
        world.add(NPCFactory::create(NpcType::Dragon, "FarAway", {100, 100}));

        world.print_all();
        
        std::cout << "\n--- Starting Battle Cycle ---\n";
        world.start_fight();

        std::cout << "\n--- Final World State ---\n";
        world.print_all();
        NPCFactory::saveToFile(world, "final_state.txt");
        
    } catch (const std::exception& e) {
        std::cerr << "\nFATAL ERROR during simulation: " << e.what() << "\n";
        return 1;
    }

    std::cout << "\nSimulation finished successfully. Check simulation_log.txt and final_state.txt.\n";
    return 0;
}