#pragma once
#include "coordinate.h"
#include "creature.h"

namespace s21 {

Coordinate generateFood(int arenaWidth, int arenaHeight, const Creature& creature);

}  // namespace s21
