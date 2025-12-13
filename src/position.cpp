#include "position.h"
#include <stdexcept>
#include <string>

Position::Position(int x_val, int y_val) : x(x_val), y(y_val) {
    if (!isValid()) {
        throw std::runtime_error("Position out of bounds [0-500]: (" + 
                               std::to_string(x) + ", " + 
                               std::to_string(y) + ")");
    }
}

bool Position::isValid() const {
    return x >= 0 && x <= 500 && y >= 0 && y <= 500;
}

double distance(const Position& a, const Position& b) {
    int dx = a.x - b.x;
    int dy = a.y - b.y;
    return std::sqrt(static_cast<double>(dx * dx + dy * dy));
}