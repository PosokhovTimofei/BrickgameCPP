#include "creature.h"

namespace s21 {

Creature::Creature(int arenaWidth, int arenaHeight)
    : arenaWidth(arenaWidth), arenaHeight(arenaHeight), movementDirection(RIGHTWARD) {
    int initialLength = 4;
    int startX = arenaWidth / 2;
    int startY = arenaHeight / 2;
    for (int i = 0; i < initialLength; ++i) {
        segments.push_back(Coordinate{startX - i, startY});
    }
}

void Creature::advance() {
    Coordinate newHead = segments[0];
    switch (movementDirection) {
        case UPWARD: newHead.y -= 1; break;
        case DOWNWARD: newHead.y += 1; break;
        case LEFTWARD: newHead.x -= 1; break;
        case RIGHTWARD: newHead.x += 1; break;
    }
    segments.insert(segments.begin(), newHead);
    segments.pop_back();
}

void Creature::updateDirection(MovementDirection newDirection) {
    if ((movementDirection == UPWARD && newDirection != DOWNWARD) ||
        (movementDirection == DOWNWARD && newDirection != UPWARD) ||
        (movementDirection == LEFTWARD && newDirection != RIGHTWARD) ||
        (movementDirection == RIGHTWARD && newDirection != LEFTWARD)) {
        movementDirection = newDirection;
    }
}

void Creature::extendBody() {
    segments.push_back(segments.back());
}

bool Creature::detectCollision() const {
    const Coordinate& head = segments[0];
    if (head.x < 0 || head.x >= arenaWidth || head.y < 0 || head.y >= arenaHeight) {
        return true;
    }
    for (std::size_t i = 1; i < segments.size(); ++i) {
        if (head.x == segments[i].x && head.y == segments[i].y) {
            return true;
        }
    }
    return false;
}

bool Creature::detectFoodConsumption(const Coordinate& foodPosition) const {
    return segments[0].x == foodPosition.x && segments[0].y == foodPosition.y;
}

const std::vector<Coordinate>& Creature::getSegments() const {
    return segments;
}

int Creature::getSize() const {
    return segments.size();
}

int Creature::getArenaWidth() const {
    return arenaWidth;
}

int Creature::getArenaHeight() const {
    return arenaHeight;
}

}  // namespace s21
