#pragma once

#include <cmath>
#include <stdexcept>

class Position {
public:
    int x{};
    int y{};

    Position(int x_val, int y_val);
    
    bool isValid() const;
};

double distance(const Position& a, const Position& b);