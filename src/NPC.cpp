#include "NPC.h"
#include "visitor.h" 
#include <iostream>

std::string NpcTypeToString(NpcType type) {
    switch (type) {
        case NpcType::Elf: return "Elf";
        case NpcType::Dragon: return "Dragon";
        case NpcType::Druid: return "Druid";
        default: return "Unknown";
    }
}

NPC::NPC(double x, double y, const std::string& name, const NpcType type)
    : x(x), y(y), name(name), type(type) {}

double NPC::GetX() const { return x; }
double NPC::GetY() const { return y; }
const std::string& NPC::Name() const { return name; }
NpcType NPC::Type() const { return type; }

void NPC::print() const {
    std::cout << NpcTypeToString(type) << " [" << name << "] at (" << x << ", " << y << ")" << std::endl;
}

Elf::Elf(double x, double y, const std::string& name)
    : NPC(x, y, name, NpcType::Elf) {}

void Elf::Accept(Visitor& visitor) {
    visitor.visit(*this); 
}

Dragon::Dragon(double x, double y, const std::string& name)
    : NPC(x, y, name, NpcType::Dragon) {}

void Dragon::Accept(Visitor& visitor) {
    visitor.visit(*this); 
}

Druid::Druid(double x, double y, const std::string& name)
    : NPC(x, y, name, NpcType::Druid) {}

void Druid::Accept(Visitor& visitor) {
    visitor.visit(*this); 
}