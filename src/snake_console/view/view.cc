#include "view.h"
#include <ncurses.h>

namespace s21 {

void renderGame(const Creature& creature, const Coordinate& foodPosition, int topScore) {
    clear();

    int width = creature.getArenaWidth();
    int height = creature.getArenaHeight();

    // Рисуем рамку
    attron(COLOR_PAIR(3));
    for (int x = 0; x < width + 2; ++x) {
        mvprintw(0, x * 2, "#");
        mvprintw((height + 1), x * 2, "#");
    }
    for (int y = 1; y <= height; ++y) {
        mvprintw(y, 0, "#");
        mvprintw(y, (width + 1) * 2, "#");
    }
    attroff(COLOR_PAIR(3));

    // Рисуем еду
    attron(COLOR_PAIR(2));
    mvprintw(foodPosition.y + 1, foodPosition.x * 2 + 1, "@");
    attroff(COLOR_PAIR(2));

    // Рисуем тело существа
    for (size_t i = 0; i < creature.getSegments().size(); ++i) {
        const Coordinate& segment = creature.getSegments()[i];

        if (i == 0) {
            // Голову рисуем желтым цветом
            attron(COLOR_PAIR(4));
            mvprintw(segment.y + 1, segment.x * 2 + 1, "[]");
            attroff(COLOR_PAIR(4));
        } else {
            // Остальные части тела рисуем зеленым цветом
            attron(COLOR_PAIR(1));
            mvprintw(segment.y + 1, segment.x * 2 + 1, "[]");
            attroff(COLOR_PAIR(1));
        }
    }

    // Вывод счёта
    attron(COLOR_PAIR(4));
    mvprintw(0, 45, "Score: %d", creature.getSize());
    mvprintw(1, 45, "Top Score: %d", topScore);
    attroff(COLOR_PAIR(4));

    refresh();
}

}  // namespace s21
