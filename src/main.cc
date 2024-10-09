#include "gui/desktop/gui_interface.h"
#include "brick_game/snake/snake_game.h"

// Переменная для хранения ID таймера


// Обновленный код для обновления змейки
gboolean update_snake(gpointer data) {
    GtkWidget *widget = static_cast<GtkWidget*>(data);
    Snake *snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(widget), "snake"));
    Point *food = static_cast<Point*>(g_object_get_data(G_OBJECT(widget), "food"));

    if (!snake || !food) {
        g_print("Error: Snake or food data not found!\n");
        return FALSE;  // Если данные не найдены, останавливаем таймер
    }

    // Проверяем на столкновение
    if (snake->checkCollision()) {
        game_over(widget);
        return FALSE;  // Если игра окончена, останавливаем таймер
    }

    // Двигаем змейку
    snake->move();

    // Проверяем на столкновение с едой
    if (snake->checkFoodCollision(*food)) {
        snake->grow();
        *food = generateRandomFood(snake->getGridWidth(), snake->getGridHeight(), *snake);
    }

    // Перерисовываем окно
    gtk_widget_queue_draw(widget);

    return TRUE;  // Возвращаем TRUE, чтобы таймер продолжал работать
}

void start_game(GtkWidget *button, gpointer data) {
    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(button), "snake"));

    if (snake == nullptr) {
        snake = new Snake(20, 20);
        g_object_set_data(G_OBJECT(button), "snake", snake);
    } else {
        *snake = Snake(20, 20);
    }

    GtkWidget *window = gtk_widget_get_toplevel(button);
    GtkWidget *box = gtk_widget_get_parent(button);

    // Удаляем все элементы интерфейса
    GList *children = gtk_container_get_children(GTK_CONTAINER(box));
    for (GList *iter = children; iter != nullptr; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);

    // Создаем область рисования
    GtkWidget *drawing_area = gtk_drawing_area_new();
    gtk_widget_set_size_request(drawing_area, 400, 400);
    gtk_box_pack_start(GTK_BOX(box), drawing_area, TRUE, TRUE, 0);

    // Связываем объект Snake с областью рисования
    g_object_set_data(G_OBJECT(drawing_area), "snake", snake);

    // Создаем еду
    Point* food = new Point(generateRandomFood(snake->getGridWidth(), snake->getGridHeight(), *snake));
    g_object_set_data(G_OBJECT(drawing_area), "food", food);

    // Устанавливаем начальную скорость
    current_speed = normal_speed;

    // Подключаем сигнал для отрисовки и обновления змейки
    g_signal_connect(drawing_area, "draw", G_CALLBACK(draw_callback), snake);
    update_snake_timer_id = g_timeout_add(current_speed, update_snake, drawing_area);

    // Включаем поддержку нажатий клавиш для окна
    gtk_widget_add_events(window, GDK_KEY_PRESS_MASK | GDK_KEY_RELEASE_MASK);
    g_signal_connect(window, "key-press-event", G_CALLBACK(key_press_event), drawing_area);
    g_signal_connect(window, "key-release-event", G_CALLBACK(key_release_event), drawing_area);

    gtk_widget_show_all(window);
}


// Функция для окончания игры
void game_over(GtkWidget* drawing_area) {
    GtkWidget *window = gtk_widget_get_toplevel(drawing_area);
    GtkWidget *box = gtk_widget_get_parent(drawing_area);

    // Удаляем область рисования
    gtk_widget_destroy(drawing_area);

    // Удаляем старые виджеты (если они есть)
    GList *children = gtk_container_get_children(GTK_CONTAINER(box));
    for (GList *iter = children; iter != nullptr; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);

    // Создаем метку "YOU'VE LOST"
    GtkWidget *label = gtk_label_new("YOU'VE LOST!");

    // Применяем стиль для текста
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider,
        "label { "
        "font-size: 48px; "
        "font-weight: bold; "
        "color: red; "
        //"text-transform: uppercase; "
        "}", -1, NULL);

    GtkStyleContext *context = gtk_widget_get_style_context(label);
    gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

    gtk_box_pack_start(GTK_BOX(box), label, TRUE, TRUE, 0);

    // Создаем кнопку для перезапуска игры
    GtkWidget *button = gtk_button_new_with_label("Restart Game");
    gtk_widget_set_size_request(button, 100, 50);
    gtk_widget_set_halign(button, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(button, GTK_ALIGN_CENTER);

    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);

    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(window), "snake"));
    g_object_set_data(G_OBJECT(button), "snake", snake);

    g_signal_connect(button, "clicked", G_CALLBACK(start_game), snake);

    gtk_widget_show_all(window);
}

// Основная функция активации приложения
void activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window;
    GtkWidget *button;
    GtkWidget *box;

    // Создаем окно приложения
    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Snake Game");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 400);

    // Создаем контейнер
    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(window), box);

    // Создаем кнопку "Start Game"
    button = gtk_button_new_with_label("Start Game");
    gtk_widget_set_size_request(button, 100, 50);
    gtk_widget_set_halign(button, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(button, GTK_ALIGN_CENTER);

    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);

    Snake* snake = new Snake(20, 20);
    g_object_set_data(G_OBJECT(button), "snake", snake);

    g_signal_connect(button, "clicked", G_CALLBACK(start_game), snake);

    gtk_widget_show_all(window);
}

// Главная функция
int main(int argc, char **argv) {
    GtkApplication *app;
    int status;

    app = gtk_application_new("org.gtk.example", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), nullptr);

    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}
