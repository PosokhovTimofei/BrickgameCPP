#ifndef SNAKE_GAME_H
#define SNAKE_GAME_H

#include <vector>
#include <cstdlib>
#include <cmath>

namespace s21 {

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};


// Структура для представления точки на поле (x, y)
struct Point {
    int x, y;
};

class Snake {
public:
    Snake(int gridWidth, int gridHeight);
    void move();
    void grow();
    bool checkCollision();
    const std::vector<Point>& getBody() const;
    int getLength() const;

    // Методы для получения размеров сетки
    int getGridWidth() const;
    int getGridHeight() const;

    // Метод для смены направления
    void setDirection(Direction newDirection);
    bool checkFoodCollision(Point food);

    
    

private:
    std::vector<Point> body;
    int gridWidth, gridHeight;
    Direction direction;
    bool isAlive;
};



Point generateRandomFood(int gridWidth, int gridHeight, const Snake& snake);
}

#endif // SNAKE_GAME_H
