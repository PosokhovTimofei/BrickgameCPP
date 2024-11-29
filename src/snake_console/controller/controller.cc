#include "controller.h"
#include <ncurses.h>
#include <thread>
#include <chrono>

namespace s21 {

Controller::Controller(Creature& creature, int& topScore, bool& is_boost_enabled, int& active_speed)
    : creature(creature), topScore(topScore), is_boost_enabled(is_boost_enabled), active_speed(active_speed) {}

void Controller::handleInput(int ch) {
    switch (ch) {
        case KEY_UP:
            creature.updateDirection(UPWARD);
            break;
        case KEY_DOWN:
            creature.updateDirection(DOWNWARD);
            break;
        case KEY_LEFT:
            creature.updateDirection(LEFTWARD);
            break;
        case KEY_RIGHT:
            creature.updateDirection(RIGHTWARD);
            break;
        case 'w':
            is_boost_enabled = true;
            break;
        case 'q':
            exit(0); // Exit the game
    }
}

void Controller::updateGame() {
    active_speed = is_boost_enabled ? 100 : 200;
    creature.advance();
}

}  // namespace s21
