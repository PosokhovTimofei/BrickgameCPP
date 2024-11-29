#include "food.h"
#include <cstdlib>
#include <algorithm>

namespace s21 {

Coordinate generateFood(int arenaWidth, int arenaHeight, const Creature& creature) {
    Coordinate food;
    bool isOnCreature;

    do {
        food.x = rand() % arenaWidth;
        food.y = rand() % arenaHeight;
        isOnCreature = std::any_of(creature.getSegments().begin(), creature.getSegments().end(),
                                   [&food](const Coordinate& segment) {
                                       return segment.x == food.x && segment.y == food.y;
                                   });
    } while (isOnCreature);

    return food;
}

}  // namespace s21
