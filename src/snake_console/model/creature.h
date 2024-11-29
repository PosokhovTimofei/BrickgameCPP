#pragma once
#include <vector>
#include "coordinate.h"

namespace s21 {

enum MovementDirection { UPWARD, DOWNWARD, LEFTWARD, RIGHTWARD };

class Creature {
private:
    int arenaWidth;
    int arenaHeight;
    MovementDirection movementDirection;
    std::vector<Coordinate> segments;

public:
    Creature(int arenaWidth, int arenaHeight);
    void advance();
    void updateDirection(MovementDirection newDirection);
    void extendBody();
    bool detectCollision() const;
    bool detectFoodConsumption(const Coordinate& foodPosition) const;

    const std::vector<Coordinate>& getSegments() const;
    int getSize() const;
    int getArenaWidth() const;
    int getArenaHeight() const;
};

}  // namespace s21
