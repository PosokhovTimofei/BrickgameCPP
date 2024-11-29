#pragma once
#include "../model/creature.h"
#include "../model/food.h"
#include "../model/score.h"

namespace s21 {

class Controller {
private:
    Creature& creature;
    int& topScore;
    bool& is_boost_enabled;
    int& active_speed;

public:
    Controller(Creature& creature, int& topScore, bool& is_boost_enabled, int& active_speed);
    void handleInput(int ch);
    void updateGame();
};

}  // namespace s21
