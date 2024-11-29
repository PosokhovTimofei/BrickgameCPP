#pragma once
#include "../model/creature.h"
#include "../model/food.h"

namespace s21 {

void renderGame(const Creature& creature, const Coordinate& foodPosition, int topScore);

}  // namespace s21
