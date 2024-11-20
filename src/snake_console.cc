#include <ncurses.h>
#include <thread>
#include <chrono>
#include <vector>
#include <algorithm>
#include "brick_game/snake/snake_game.h"
#include "gui/desktop/gui_interface.h"

namespace s21 {

// Глобальная переменная для состояния игры
bool is_game_active = true;

// Отрисовка игрового поля и состояния змейки
void draw(const Snake& snake, const Point& food) {
    clear(); // Очищаем экран для обновления

    int width = snake.getGridWidth();
    int height = snake.getGridHeight();

    // Рисуем рамку
    for (int x = 0; x < width + 2; ++x) {
        mvprintw(0, x, "#");             // Верхняя граница
        mvprintw(height + 1, x, "#");    // Нижняя граница
    }
    for (int y = 1; y <= height; ++y) {
        mvprintw(y, 0, "#");             // Левая граница
        mvprintw(y, width + 1, "#");     // Правая граница
    }

    // Рисуем еду
    // Отрисовка еды (с учетом рамки)
    mvprintw(food.y + 1, food.x * 2 + 1, "@");


    // Рисуем тело змейки
    for (size_t i = 0; i < snake.getBody().size(); ++i) {
        const Point& segment = snake.getBody()[i];

        // Отображаем каждый сегмент змейки как []
        mvprintw(segment.y + 1, segment.x * 2 + 1, "[]"); // x * 2 для выравнивания с учетом ширины символа
    }

    // Вывод информации о счете
    mvprintw(height + 3, 0, "Score: %d", snake.getLength());
    refresh(); // Обновляем экран
}

void gameLoop() {
    int current_speed = 200;  // Устанавливаем скорость змейки

    int gridWidth = 40;
    int gridHeight = 15;

    Snake snake(gridWidth, gridHeight);
    Point food = generateRandomFood(gridWidth, gridHeight, snake);

    // Инициализация ncurses
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    while (is_game_active) {
        int ch = getch();
        switch (ch) {
            case KEY_UP:
                snake.setDirection(UP);
                break;
            case KEY_DOWN:
                snake.setDirection(DOWN);
                break;
            case KEY_LEFT:
                snake.setDirection(LEFT);
                break;
            case KEY_RIGHT:
                snake.setDirection(RIGHT);
                break;
            case 'q':
                is_game_active = false;
                break;
        }

        snake.move();

        if (snake.checkCollision()) {
            mvprintw(gridHeight -8, 6, "Game Over! Press 'q' to exit.");
            refresh();
            while (getch() != 'q') {}
            break;
        }

        if (snake.checkFoodCollision(food)) {
            snake.grow();
            food = generateRandomFood(gridWidth, gridHeight, snake);
        }

        draw(snake, food);
        std::this_thread::sleep_for(std::chrono::milliseconds(current_speed));
    }

    endwin();
}

} // namespace s21

// Точка входа для консольной версии
int main() {
    std::srand(std::time(nullptr)); // Инициализация генератора случайных чисел
    s21::gameLoop();
    return 0;
}
