#include "gui/desktop/gui_interface.h"
#include "brick_game/snake/snake_game.h"

// Функция для обновления змейки
gboolean update_snake(gpointer data) {
    GtkWidget* drawing_area = static_cast<GtkWidget*>(data);

    // Получаем объект Snake из области рисования
    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(drawing_area), "snake"));
    Point* food = static_cast<Point*>(g_object_get_data(G_OBJECT(drawing_area), "food"));

    // Двигаем змейку
    snake->move();

    // Проверяем, съела ли змейка еду
    if (snake->checkFoodCollision(*food)) {
        snake->grow();  // Увеличиваем змейку
        *food = generateRandomFood(snake->getGridWidth(), snake->getGridHeight());  // Генерируем новую еду
    }

    // Проверяем, произошло ли столкновение
    if (snake->checkCollision()) {
        // Столкновение произошло, игра заканчивается
        game_over(drawing_area);
        return FALSE;  // Возвращаем FALSE, чтобы остановить таймер
    }

    // Перерисовываем область рисования
    gtk_widget_queue_draw(drawing_area);

    return TRUE;  // Возвращаем TRUE, чтобы таймер продолжал работать
}


void start_game(GtkWidget *button, gpointer data) {
    Snake* snake = static_cast<Snake*>(data);

    // Сброс состояния змейки (перезапуск)
    *snake = Snake(20, 20);  // Создаем новую змейку с начальным состоянием

    // Преобразуем виджет в окно и получаем его содержимое
    GtkWidget *window = gtk_widget_get_toplevel(button);
    GtkWidget *box = gtk_widget_get_parent(button);

    // Удаляем кнопку из контейнера
    gtk_widget_destroy(button);

    // Создаем область рисования для игры
    GtkWidget *drawing_area = gtk_drawing_area_new();
    gtk_widget_set_size_request(drawing_area, 400, 400);  // Размер игрового поля     
    gtk_box_pack_start(GTK_BOX(box), drawing_area, TRUE, TRUE, 0);

    // Связываем объект Snake с областью рисования
    g_object_set_data(G_OBJECT(drawing_area), "snake", snake);

    Point* food = new Point(generateRandomFood(snake->getGridWidth(), snake->getGridHeight()));
    g_object_set_data(G_OBJECT(drawing_area), "food", food);

    // Подключаем событие "draw" для отрисовки змейки
    g_signal_connect(drawing_area, "draw", G_CALLBACK(draw_callback), snake);

    // Запускаем таймер для обновления состояния змейки
    g_timeout_add(200, update_snake, drawing_area);

    // Показываем обновлённые виджеты окна
    gtk_widget_show_all(window);
}


void game_over(GtkWidget* drawing_area) {
    GtkWidget *window = gtk_widget_get_toplevel(drawing_area);
    GtkWidget *box = gtk_widget_get_parent(drawing_area);

    // Удаляем область рисования
    gtk_widget_destroy(drawing_area);

    // Создаем кнопку для перезапуска игры
    GtkWidget *button = gtk_button_new_with_label("You've lost");
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);

    // Подключаем кнопку к функции перезапуска
    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(window), "snake"));
    g_signal_connect(button, "clicked", G_CALLBACK(start_game), snake);

    // Обновляем окно
    gtk_widget_show_all(window);
}


// Функция для создания начального окна с кнопкой
void activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window;
    GtkWidget *button;
    GtkWidget *box;
    Snake* snake = static_cast<Snake*>(user_data);

    // Создаем основное окно
    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Snake Game");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 400);

    // Создаем контейнер для размещения кнопки
    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(window), box);

    // Создаем кнопку "Start"
    button = gtk_button_new_with_label("Start Game");
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);

    // Подключаем событие нажатия на кнопку к функции старта игры
    g_signal_connect(button, "clicked", G_CALLBACK(start_game), snake);

    // Подключаем обработчик нажатий клавиш к окну
    gtk_widget_add_events(window, GDK_KEY_PRESS_MASK);  // Добавляем поддержку событий клавиатуры
    g_signal_connect(window, "key-press-event", G_CALLBACK(key_press_event), snake);

    gtk_widget_show_all(window);  // Показываем все виджеты окна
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
