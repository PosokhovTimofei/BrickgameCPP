#include "snake_game.h"
// #include "../../gui/desktop/gui_interface.h"

namespace s21 {

int high_score = 0;
bool is_game_active = true;
int level = 1;
int current_speed = 200;
int normal_speed = 200;          
int accelerated_speed = 90;     
bool is_accelerated = false;     



void load_high_score() {
    std::ifstream infile("champion_snake.txt");
    if (infile.is_open()) {
        infile >> high_score;
        infile.close();
    }
}

void save_high_score(int score) {
    std::ofstream outfile("champion_snake.txt");
    if (outfile.is_open()) {
        outfile << score;
        outfile.close();
    }
}

int Snake::getLength() const {
    return body.size();  // Предполагается, что body — это контейнер, содержащий сегменты змейки
}


Snake::Snake(int gridWidth, int gridHeight)
    : gridWidth(gridWidth), gridHeight(gridHeight), direction(Direction::RIGHT), isAlive(true) {
    
    int initialLength = 5;
    int startX = gridWidth / 2;
    int startY = gridHeight / 2;

    for (int i = 0; i < initialLength; ++i) {
        body.push_back(Point{startX - i, startY});
    }
}

void Snake::move() {
    Point newHead = body[0];

    switch (direction) {
        case Direction::UP:
            newHead.y -= 1;
            break;
        case Direction::DOWN:
            newHead.y += 1;
            break;
        case Direction::LEFT:
            newHead.x -= 1;
            break;
        case Direction::RIGHT:
            newHead.x += 1;
            break;
    }

    // Перемещаем змею
    body.insert(body.begin(), newHead);  // Новая голова
    body.pop_back();  // Удаляем последний элемент (хвост)
}

void Snake::setDirection(Direction newDirection) {
    // Проверяем, чтобы змейка не разворачивалась на 180 градусов
     if ((direction == UP && newDirection != DOWN) ||
         (direction == DOWN && newDirection != UP) ||
         (direction == LEFT && newDirection != RIGHT) ||
         (direction == RIGHT && newDirection != LEFT)) {
        direction = newDirection;
    }
}

void Snake::grow() {
    body.push_back(body.back());  // Добавляем сегмент к змейке, копируя последний элемент
}

bool Snake::checkCollision() {
    const Point& head = body[0];
    // Проверка на столкновение с границами
    if (head.x < 0 || head.x >= gridWidth || head.y < 0 || head.y >= gridHeight)
        return true;

    // Проверка на столкновение с телом
    for (std::size_t i = 1; i < body.size(); ++i) {
        if (head.x == body[i].x && head.y == body[i].y)
            return true;
    }
    return false;
}

const std::vector<Point>& Snake::getBody() const {
    return body;
}

int Snake::getGridWidth() const {
    return gridWidth;
}

int Snake::getGridHeight() const {
    return gridHeight;
}

bool Snake::checkFoodCollision(Point food) {
    // Проверка, совпадает ли координата головы змейки с координатами еды
    const Point& head = body[0];
    return (head.x == food.x && head.y == food.y);
}



Point generateRandomFood(int gridWidth, int gridHeight, const Snake& snake) {
    Point food;
    bool isOnSnake = true;

    // Продолжаем генерировать еду, пока она не окажется на пустом месте
    while (isOnSnake) {
        food.x = rand() % gridWidth;
        food.y = rand() % gridHeight;

        // Предполагаем, что еда на пустом месте
        isOnSnake = false;

        // Проверяем, находится ли еда на теле змейки
        for (const Point& segment : snake.getBody()) {
            if (segment.x == food.x && segment.y == food.y) {
                isOnSnake = true;
                break;
            }
        }
    }

    return food;
}
}