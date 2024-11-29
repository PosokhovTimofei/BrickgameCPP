#include "model/creature.h"
#include "model/food.h"
#include "view/view.h"
#include "controller/controller.h"
#include <ncurses.h>
#include <thread>
#include <chrono>

int main() {
    const std::string topScoreFile = "champion.txt";
    int topScore = s21::loadTopScore(topScoreFile);

    bool is_boost_enabled = false;
    int active_speed = 200;  // Создайте переменную для скорости

    int arenaWidth = 20;
    int arenaHeight = 25;
    s21::Creature creature(arenaWidth, arenaHeight);
    s21::Coordinate food = s21::generateFood(arenaWidth, arenaHeight, creature);

    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    // Настройка цветов
    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);  // Рамка
    init_pair(2, COLOR_RED, COLOR_BLACK);    // Еда
    init_pair(3, COLOR_CYAN, COLOR_BLACK);   // Существа
    init_pair(4, COLOR_YELLOW, COLOR_BLACK); // Текст

    // Передаем переменную active_speed в контроллер
    s21::Controller controller(creature, topScore, is_boost_enabled, active_speed);

    while (true) {
        int ch = getch();
        controller.handleInput(ch);

        if (creature.detectCollision()) {
            mvprintw(arenaHeight + 3, 0, "Game Over! Press 'q' to exit.");
            refresh();
            while (getch() != 'q') {}
            break;
        }

        if (creature.detectFoodConsumption(food)) {
            creature.extendBody();
            food = s21::generateFood(arenaWidth, arenaHeight, creature);
        }

        if (creature.getSize() > topScore) {
            topScore = creature.getSize();
            s21::saveTopScore(topScoreFile, topScore);
        }

        controller.updateGame();
        s21::renderGame(creature, food, topScore);
        std::this_thread::sleep_for(std::chrono::milliseconds(active_speed));  // Используем переменную active_speed
    }

    endwin();
    return 0;
}

