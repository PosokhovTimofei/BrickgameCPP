#include <ncurses.h>
#include <thread>
#include <chrono>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>

namespace s21 {

// Флаги и переменные для игры
bool is_boost_enabled = false;  // Флаг ускорения
int base_speed = 200;           // Обычная скорость (мс)
int boost_speed = 100;          // Ускоренная скорость (мс)
int active_speed = base_speed;  // Текущая скорость
bool is_playing = true;         // Флаг активности игры

// Структура для координат
struct Coordinate {
    int x, y;
};

// Перечисление для направления движения
enum MovementDirection { UPWARD, DOWNWARD, LEFTWARD, RIGHTWARD };

// Класс для змейки (создаём Creature вместо Snake)
class Creature {
public:
    Creature(int arenaWidth, int arenaHeight)
        : arenaWidth(arenaWidth), arenaHeight(arenaHeight), movementDirection(RIGHTWARD) {
        int initialLength = 4;
        int startX = arenaWidth / 2;
        int startY = arenaHeight / 2;

        for (int i = 0; i < initialLength; ++i) {
            segments.push_back(Coordinate{startX - i, startY});
        }
    }

    void advance() {
        Coordinate newHead = segments[0];

        switch (movementDirection) {
            case UPWARD:
                newHead.y -= 1;
                break;
            case DOWNWARD:
                newHead.y += 1;
                break;
            case LEFTWARD:
                newHead.x -= 1;
                break;
            case RIGHTWARD:
                newHead.x += 1;
                break;
        }

        segments.insert(segments.begin(), newHead);
        segments.pop_back();
    }

    void updateDirection(MovementDirection newDirection) {
        if ((movementDirection == UPWARD && newDirection != DOWNWARD) ||
            (movementDirection == DOWNWARD && newDirection != UPWARD) ||
            (movementDirection == LEFTWARD && newDirection != RIGHTWARD) ||
            (movementDirection == RIGHTWARD && newDirection != LEFTWARD)) {
            movementDirection = newDirection;
        }
    }

    void extendBody() {
        segments.push_back(segments.back());
    }

    bool detectCollision() const {
        const Coordinate& head = segments[0];

        if (head.x < 0 || head.x >= arenaWidth || head.y < 0 || head.y >= arenaHeight) {
            return true;
        }

        for (size_t i = 1; i < segments.size(); ++i) {
            if (head.x == segments[i].x && head.y == segments[i].y) {
                return true;
            }
        }

        return false;
    }

    bool detectFoodConsumption(const Coordinate& foodPosition) const {
        return segments[0].x == foodPosition.x && segments[0].y == foodPosition.y;
    }

    const std::vector<Coordinate>& getSegments() const { return segments; }
    int getSize() const { return segments.size(); }
    int getArenaWidth() const { return arenaWidth; }
    int getArenaHeight() const { return arenaHeight; }

private:
    std::vector<Coordinate> segments;
    int arenaWidth, arenaHeight;
    MovementDirection movementDirection;
};

// Работа с рекордами
int loadTopScore(const std::string& filePath) {
    std::ifstream file(filePath);
    int topScore = 0;
    if (file.is_open()) {
        file >> topScore;
        file.close();
    }
    return topScore;
}

void saveTopScore(const std::string& filePath, int score) {
    std::ofstream file(filePath);
    if (file.is_open()) {
        file << score;
        file.close();
    }
}

// Генерация еды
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

// Отрисовка игры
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

// Основной игровой цикл
void mainGameCycle() {
    const std::string topScoreFile = "champion.txt";
    int topScore = loadTopScore(topScoreFile);

    int arenaWidth = 20;
    int arenaHeight = 25;

    Creature creature(arenaWidth, arenaHeight);
    Coordinate food = generateFood(arenaWidth, arenaHeight, creature);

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

    while (is_playing) {
        int ch = getch();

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
                is_playing = false;
                break;
        }

        if (ch == ERR) {
            is_boost_enabled = false;
        }

        active_speed = is_boost_enabled ? boost_speed : base_speed;

        creature.advance();

        if (creature.detectCollision()) {
            mvprintw(arenaHeight + 3, 0, "Game Over! Press 'q' to exit.");
            refresh();
            while (getch() != 'q') {}
            break;
        }

        if (creature.detectFoodConsumption(food)) {
            creature.extendBody();
            food = generateFood(arenaWidth, arenaHeight, creature);
        }

        if (creature.getSize() > topScore) {
            topScore = creature.getSize();
            saveTopScore(topScoreFile, topScore);
        }

        renderGame(creature, food, topScore);

        std::this_thread::sleep_for(std::chrono::milliseconds(active_speed));
    }

    endwin();
}

} // namespace s21

int main() {
    std::srand(std::time(nullptr));
    s21::mainGameCycle();
    return 0;
}
