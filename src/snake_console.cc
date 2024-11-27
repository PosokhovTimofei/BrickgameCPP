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

bool is_accelerated = false;  // Флаг ускорения
int normal_speed = 200;       // Обычная скорость (мс)
int accelerated_speed = 100;  // Ускоренная скорость (мс)
int current_speed = normal_speed; // Текущая скорость

struct Point {
    int x, y;
};

enum Direction { UP, DOWN, LEFT, RIGHT };

class Snake {
public:
    Snake(int gridWidth, int gridHeight)
        : gridWidth(gridWidth), gridHeight(gridHeight), direction(RIGHT) {
        int initialLength = 4;
        int startX = gridWidth / 2;
        int startY = gridHeight / 2;

        for (int i = 0; i < initialLength; ++i) {
            body.push_back(Point{startX - i, startY});
        }
    }

    void move() {
        Point newHead = body[0];

        switch (direction) {
            case UP:
                newHead.y -= 1;
                break;
            case DOWN:
                newHead.y += 1;
                break;
            case LEFT:
                newHead.x -= 1;
                break;
            case RIGHT:
                newHead.x += 1;
                break;
        }

        body.insert(body.begin(), newHead);
        body.pop_back();
    }

    void setDirection(Direction newDirection) {
        if ((direction == UP && newDirection != DOWN) ||
            (direction == DOWN && newDirection != UP) ||
            (direction == LEFT && newDirection != RIGHT) ||
            (direction == RIGHT && newDirection != LEFT)) {
            direction = newDirection;
        }
    }

    void grow() {
        body.push_back(body.back());
    }

    bool checkCollision() const {
        const Point& head = body[0];

        if (head.x < 0 || head.x >= gridWidth || head.y < 0 || head.y >= gridHeight) {
            return true;
        }

        for (size_t i = 1; i < body.size(); ++i) {
            if (head.x == body[i].x && head.y == body[i].y) {
                return true;
            }
        }

        return false;
    }

    bool checkFoodCollision(const Point& food) const {
        return body[0].x == food.x && body[0].y == food.y;
    }

    const std::vector<Point>& getBody() const { return body; }
    int getLength() const { return body.size(); }
    int getGridWidth() const { return gridWidth; }
    int getGridHeight() const { return gridHeight; }

private:
    std::vector<Point> body;
    int gridWidth, gridHeight;
    Direction direction;
};

int readHighScore(const std::string& filename) {
    std::ifstream file(filename);
    int highScore = 0;
    if (file.is_open()) {
        file >> highScore;
        file.close();
    }
    return highScore;
}

void writeHighScore(const std::string& filename, int score) {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << score;
        file.close();
    }
}

Point generateRandomFoodd(int gridWidth, int gridHeight, const Snake& snake) {
    Point food;
    bool isOnSnake;

    do {
        food.x = rand() % gridWidth;
        food.y = rand() % gridHeight;

        isOnSnake = std::any_of(snake.getBody().begin(), snake.getBody().end(),
                                [&food](const Point& segment) {
                                    return segment.x == food.x && segment.y == food.y;
                                });
    } while (isOnSnake);

    return food;
}

bool is_game_active = true;

void draw(const Snake& snake, const Point& food, int highScore) {
    clear();

    int width = snake.getGridWidth();
    int height = snake.getGridHeight();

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
    mvprintw(food.y + 1, food.x * 2 + 1, "@");
    attroff(COLOR_PAIR(2));

     // Рисуем тело змейки
    for (size_t i = 0; i < snake.getBody().size(); ++i) {
        const Point& segment = snake.getBody()[i];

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
    mvprintw(0, 45, "Score: %d", snake.getLength());
    mvprintw(1, 45, "High Score: %d", highScore);
    attroff(COLOR_PAIR(4));

    refresh();
}

void gameLoop() {
    const std::string highScoreFile = "champion.txt";
    int highScore = readHighScore(highScoreFile);

    int gridWidth = 20;
    int gridHeight = 25;

    Snake snake(gridWidth, gridHeight);
    Point food = generateRandomFoodd(gridWidth, gridHeight, snake);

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
    init_pair(3, COLOR_CYAN, COLOR_BLACK);   // Змейка
    init_pair(4, COLOR_YELLOW, COLOR_BLACK); // Текст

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
            case 'w':
                is_accelerated = true;
                break;
            case 'q':
                is_game_active = false;
                break;
        }

        if (ch == ERR) {
            is_accelerated = false;
        }

        current_speed = is_accelerated ? accelerated_speed : normal_speed;

        snake.move();

        if (snake.checkCollision()) {
            mvprintw(gridHeight + 3, 0, "Game Over! Press 'q' to exit.");
            refresh();
            while (getch() != 'q') {}
            break;
        }

        if (snake.checkFoodCollision(food)) {
            snake.grow();
            food = generateRandomFoodd(gridWidth, gridHeight, snake);
        }

        if (snake.getLength() > highScore) {
            highScore = snake.getLength();
            writeHighScore(highScoreFile, highScore);
        }

        draw(snake, food, highScore);

        std::this_thread::sleep_for(std::chrono::milliseconds(current_speed));
    }

    endwin();
}

} // namespace s21

int main() {
    std::srand(std::time(nullptr));
    s21::gameLoop();
    return 0;
}
