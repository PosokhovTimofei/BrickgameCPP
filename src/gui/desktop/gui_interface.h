#ifndef GUI_INTERFACE_H
#define GUI_INTERFACE_H

#include <fstream>
#include <gtk/gtk.h>
#include "../../brick_game/snake/snake_game.h"

namespace s21{

extern int is_pressed;
extern int current_speed;  // Начальное значение скорости в миллисекундах
extern int normal_speed;   // Обычная скорость
extern int accelerated_speed; // Ускоренная скорость при нажатии W
extern bool is_accelerated; // Флаг ускорения
extern guint update_snake_timer_id;  // ID таймера для последующего перезапуска
extern int high_score;
extern bool is_game_active; // Флаг состояния игры


extern guint update_snake_timer_id;

GtkWidget* create_window(GtkApplication *app, Snake* snake);

// Объявление функции обратного вызова для отрисовки
gboolean draw_callback(GtkWidget *widget, cairo_t *cr, gpointer data);
void game_over(GtkWidget* drawing_area);

void activate(GtkApplication *app, gpointer user_data);
void game_won(GtkWidget* drawing_area);

gboolean update_snake(gpointer data);

void restart_timer(GtkWidget *widget);
gboolean key_release_event(GtkWidget *widget, GdkEventKey *event, gpointer data);

void draw_food(cairo_t *cr, Point* food, double blockWidth, double blockHeight);
void draw_boundary(cairo_t *cr, int width);
void draw_snake_body(cairo_t *cr, const std::vector<Point>& body, double blockWidth, double blockHeight);
void draw_snake_head(cairo_t *cr, const Point& head, double blockWidth, double blockHeight);

void load_high_score();
void save_high_score(int score);

// void update_score_label(GtkLabel *score_label, int score);


// Добавляем обработчик нажатий клавиш
gboolean key_press_event(GtkWidget *widget, GdkEventKey *event, gpointer data);
}
#endif // GUI_INT
