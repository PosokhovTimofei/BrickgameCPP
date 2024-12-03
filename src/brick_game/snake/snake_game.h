#ifndef SNAKE_GAME_H
#define SNAKE_GAME_H

#include <vector>
#include <cstdlib>
#include <cmath>
#include <gtk/gtk.h>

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

extern int level;
void setup_game(GtkWidget *window, GtkWidget *drawing_area, Snake* snake);
void start_game(GtkWidget *button, gpointer data);
void clear_interface(GtkWidget *box);
GtkWidget* create_score_label(GtkWidget *box);
GtkWidget* create_level_label(GtkWidget *box);
GtkWidget* create_high_score_label(GtkWidget *box);
GtkWidget* create_drawing_area(GtkWidget *box, Snake* snake);
void restart_timer_if_needed(GtkWidget* widget);
void update_level_label(GtkLabel* level_label);
void update_score_label(GtkLabel* score_label, int score);
void handle_food_collision(Snake* snake, Point* food, GtkLabel* score_label, GtkLabel* high_score_label, GtkLabel* level_label, GtkWidget* widget);
bool check_collision(Snake* snake, GtkWidget* widget, GtkLabel* high_score_label);


Point generateRandomFood(int gridWidth, int gridHeight, const Snake& snake);
}

#endif // SNAKE_GAME_H
