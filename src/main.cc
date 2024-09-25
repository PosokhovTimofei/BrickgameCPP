#include "gui/desktop/gui_interface.h"
#include "brick_game/snake/snake_game.h"

// Функция для обновления змейки
gboolean update_snake(gpointer data) {
    GtkWidget* drawing_area = static_cast<GtkWidget*>(data);
    
    // Получаем объект Snake из области рисования
    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(drawing_area), "snake"));

    snake->move();  // Двигаем змейку

    // Перерисовываем область рисования
    gtk_widget_queue_draw(drawing_area);

    return TRUE;  // Возвращаем TRUE, чтобы таймер продолжал работать
}

void activate(GtkApplication *app, gpointer user_data) {
    Snake* snake = static_cast<Snake*>(user_data);
    GtkWidget* window = create_window(app, snake);
    
    // Получаем область рисования
    GtkWidget* drawing_area = gtk_bin_get_child(GTK_BIN(window));

    // Связываем объект Snake с областью рисования
    g_object_set_data(G_OBJECT(drawing_area), "snake", snake);

    // Запускаем таймер для обновления состояния змейки
    g_timeout_add(200, update_snake, drawing_area);
}

int main(int argc, char **argv) {
    GtkApplication *app;
    int status;

    app = gtk_application_new("org.gtk.example", G_APPLICATION_DEFAULT_FLAGS);

    Snake snake(20, 20);  // Создаем объект Snake с параметрами сетки (20x20)

    g_signal_connect(app, "activate", G_CALLBACK(activate), &snake);

    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}
