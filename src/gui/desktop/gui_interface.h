#ifndef GUI_INTERFACE_H
#define GUI_INTERFACE_H


#include <gtk/gtk.h>
#include "../../brick_game/snake/snake_game.h"

namespace s21{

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


extern guint update_snake_timer_id;  
extern guint update_snake_timer_id;

GtkWidget* create_window(GtkApplication *app, Snake* snake);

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



gboolean key_press_event(GtkWidget *widget, GdkEventKey *event, gpointer data);
}
#endif 
