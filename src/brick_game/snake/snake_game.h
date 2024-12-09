#ifndef SNAKE_GAME_H
#define SNAKE_GAME_H

#include <vector>
#include <cstdlib>
#include <cmath>
#include <fstream>
// #include <gtk/gtk.h>

namespace s21 {

enum Direction {
    UP,
    DOWN,
    LEFT,
    RIGHT
};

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

    int getGridWidth() const;
    int getGridHeight() const;

    void setDirection(Direction newDirection);
    bool checkFoodCollision(Point food);

private:
    std::vector<Point> body;
    int gridWidth, gridHeight;
    Direction direction;
    bool isAlive;
};

extern int level;
extern int is_pressed;
extern int current_speed;  
extern int normal_speed;   
extern int accelerated_speed; 
extern bool is_accelerated; 
extern int high_score;
extern bool is_game_active; 

void load_high_score();
void save_high_score(int score);

Point generateRandomFood(int gridWidth, int gridHeight, const Snake& snake);
}

#endif 
