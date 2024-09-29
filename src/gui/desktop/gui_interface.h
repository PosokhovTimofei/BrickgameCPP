#ifndef GUI_INTERFACE_H
#define GUI_INTERFACE_H

#include <gtk/gtk.h>
#include "../../brick_game/snake/snake_game.h"

GtkWidget* create_window(GtkApplication *app, Snake* snake);

// Объявление функции обратного вызова для отрисовки
gboolean draw_callback(GtkWidget *widget, cairo_t *cr, gpointer data);
void game_over(GtkWidget* drawing_area);

// Добавляем обработчик нажатий клавиш
gboolean key_press_event(GtkWidget *widget, GdkEventKey *event, gpointer data);

#endif // GUI_INTERFACE_H
