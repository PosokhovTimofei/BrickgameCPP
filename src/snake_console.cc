#include <ncurses.h>
#include <thread>
#include <chrono>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>  // Для работы с объектом std::string


namespace s21 {

bool is_accelerated = false;  // Флаг ускорения
int normal_speed = 200;       // Обычная скорость (мс)
int accelerated_speed = 100;  // Ускоренная скорость (мс)
int current_speed = normal_speed; // Текущая скорость

// Определения вспомогательных структур и перечислений
struct Point {
    int x, y;
};

enum Direction { UP, DOWN, LEFT, RIGHT };

// Класс змейки
class Snake {
public:
    Snake(int gridWidth, int gridHeight)
        : gridWidth(gridWidth), gridHeight(gridHeight), direction(RIGHT) {
        int initialLength = 4;
        int startX = gridWidth / 2;
        int startY = gridHeight / 2;

        // Инициализация змейки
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

        // Перемещаем змейку
        body.insert(body.begin(), newHead); // Добавляем новую голову
        body.pop_back();                   // Удаляем хвост
    }

    void setDirection(Direction newDirection) {
        // Не позволяем змейке разворачиваться на 180 градусов
        if ((direction == UP && newDirection != DOWN) ||
            (direction == DOWN && newDirection != UP) ||
            (direction == LEFT && newDirection != RIGHT) ||
            (direction == RIGHT && newDirection != LEFT)) {
            direction = newDirection;
        }
    }

    void grow() {
        // Добавляем к змейке новый сегмент, копируя хвост
        body.push_back(body.back());
    }

    bool checkCollision() const {
        const Point& head = body[0];

        // Проверка на столкновение с границами
        if (head.x < 0 || head.x >= gridWidth || head.y < 0 || head.y >= gridHeight) {
            return true;
        }

        // Проверка на столкновение с телом
        for (size_t i = 1; i < body.size(); ++i) {
            if (head.x == body[i].x && head.y == body[i].y) {
                return true;
            }
        }

        return false;
    }

    
    bool checkFoodCollision(const Point& food) const {
        // Проверяем, совпадает ли положение головы змейки с едой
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

// Функция для чтения рекорда из файла
    int readHighScore(const std::string& filename) {
    std::ifstream file(filename);
    int highScore = 0;
    if (file.is_open()) {
        file >> highScore;
        file.close();
    }
    return highScore;
}

// Функция для записи рекорда в файл
    void writeHighScore(const std::string& filename, int score) {
    std::ofstream file(filename);
    if (file.is_open()) {
        file << score;
        file.close();
    }
}

// Генерация случайного положения еды
Point generateRandomFoodd(int gridWidth, int gridHeight, const Snake& snake) {
    Point food;
    bool isOnSnake;

    do {
        food.x = rand() % gridWidth;
        food.y = rand() % gridHeight;

        // Проверяем, чтобы еда не оказалась на змейке
        isOnSnake = std::any_of(snake.getBody().begin(), snake.getBody().end(),
                                [&food](const Point& segment) {
                                    return segment.x == food.x && segment.y == food.y;
                                });
    } while (isOnSnake);

    return food;
}

// Глобальная переменная для состояния игры
bool is_game_active = true;

// Функция отрисовки игрового поля
void draw(const Snake& snake, const Point& food, int highScore) {
    clear(); // Очищаем экран для обновления

    int width = snake.getGridWidth();
    int height = snake.getGridHeight();

    // Рисуем рамку
    for (int x = 0; x < width + 2; ++x) {
        mvprintw(0, x * 2, "#");             // Верхняя граница
        mvprintw((height + 1), x * 2, "#");  // Нижняя граница
    }
    for (int y = 1; y <= height; ++y) {
        mvprintw(y, 0, "#");                 // Левая граница
        mvprintw(y, (width + 1) * 2, "#");   // Правая граница
    }

    // Рисуем еду (с учётом рамки)
    mvprintw(food.y + 1, food.x * 2 + 1, "@");

    // Рисуем тело змейки
    for (size_t i = 0; i < snake.getBody().size(); ++i) {
        const Point& segment = snake.getBody()[i];
        mvprintw(segment.y + 1, segment.x * 2 + 1, "[]");  // x * 2 для правильного отображения
    }

    // Вывод текущего и наибольшего счёта
    mvprintw(0, 45, "Score: %d", snake.getLength());
    mvprintw(1, 45, "High Score: %d", highScore);

    refresh(); // Обновляем экран
}




// Главный игровой цикл
void gameLoop() {
    const std::string highScoreFile = "champion.txt";
    int highScore = readHighScore(highScoreFile); // Читаем рекорд из файла

    int gridWidth = 20;       // Ширина игрового поля
    int gridHeight = 25;      // Высота игрового поля

    Snake snake(gridWidth, gridHeight);
    Point food = generateRandomFoodd(gridWidth, gridHeight, snake);

    // Инициализация ncurses
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    while (is_game_active) {
    int ch = getch();

    // Обработка нажатий клавиш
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
        case 'w': // Включение ускорения
            is_accelerated = true;
            current_speed = accelerated_speed;
            break;
        case 'q': // Выход из игры
            is_game_active = false;
            break;
    }

    // Если ни одна клавиша не нажата, снимаем ускорение
    if (ch == ERR && is_accelerated) { // ERR означает отсутствие ввода в `nodelay` режиме
        is_accelerated = false;
        current_speed = normal_speed;
    }

    // Перемещение змейки
    snake.move();

    // Проверка столкновений
    if (snake.checkCollision()) {
        mvprintw(gridHeight + 3, 0, "Game Over! Press 'q' to exit.");
        refresh();
        while (getch() != 'q') {}
        break;
    }

    // Проверка на съедание еды
    if (snake.checkFoodCollision(food)) {
        snake.grow();
        food = generateRandomFoodd(gridWidth, gridHeight, snake);
    }

    // Обновляем рекорд, если текущий счёт больше
    if (snake.getLength() > highScore) {
        highScore = snake.getLength();
        writeHighScore(highScoreFile, highScore); // Сохраняем рекорд в файл
    }

    // Отрисовка игры
    draw(snake, food, highScore);

    // Управление скоростью
    std::this_thread::sleep_for(std::chrono::milliseconds(current_speed));
}


    endwin();
}

} // namespace s21

// Точка входа
int main() {
    std::srand(std::time(nullptr)); // Инициализация генератора случайных чисел
    s21::gameLoop();
    return 0;
}
