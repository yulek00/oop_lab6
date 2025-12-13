#pragma once

#include <string>
#include <memory>

class Visitor;

enum class NpcType {
    Unknown,
    Elf,
    Dragon,
    Druid
};

class NPC {
public:
    NPC(double x, double y, const std::string& name, const NpcType type);
    virtual ~NPC() = default;

    double GetX() const;
    double GetY() const;
    const std::string& Name() const;
    NpcType Type() const;
    void print() const;
    virtual void Accept(Visitor& visitor) = 0;

private:
    double x;
    double y;
    std::string name;
    NpcType type;
};

class Elf: public NPC {
public:
    Elf(double x, double y, const std::string& name);
    void Accept(Visitor& visitor) override;
};

class Dragon: public NPC {
public:
    Dragon(double x, double y, const std::string& name);
    void Accept(Visitor& visitor) override;
};

class Druid: public NPC {
public:
    Druid(double x, double y, const std::string& name);
    void Accept(Visitor& visitor) override;
};
