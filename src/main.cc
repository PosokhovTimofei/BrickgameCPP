#include "gui/desktop/gui_interface.h"
#include "brick_game/snake/snake_game.h"

// Функция для обновления змейки
gboolean update_snake(gpointer data) {
    GtkWidget* drawing_area = static_cast<GtkWidget*>(data);

    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(drawing_area), "snake"));
    Point* food = static_cast<Point*>(g_object_get_data(G_OBJECT(drawing_area), "food"));

    snake->move();

    if (snake->checkFoodCollision(*food)) {
        snake->grow();
        *food = generateRandomFood(snake->getGridWidth(), snake->getGridHeight());
    }

    if (snake->checkCollision()) {
        game_over(drawing_area);
        return FALSE;
    }

    Point* food = static_cast<Point*>(g_object_get_data(G_OBJECT(drawing_area), "food"));

    snake->move();

    if (snake->checkFoodCollision(*food)) {
        snake->grow();
        *food = generateRandomFood(snake->getGridWidth(), snake->getGridHeight());
    }

    if (snake->checkCollision()) {
        game_over(drawing_area);
        return FALSE;
    }

    gtk_widget_queue_draw(drawing_area);

    return TRUE;
    return TRUE;
}

void start_game(GtkWidget *button, gpointer data) {
    // Получаем указатель на объект Snake
    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(button), "snake"));
    // Получаем указатель на объект Snake
    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(button), "snake"));

    // Если указатель не инициализирован, создаём новую змейку
    if (snake == nullptr) {
        snake = new Snake(20, 20);  // Создаем новую змейку с начальным состоянием
        g_object_set_data(G_OBJECT(button), "snake", snake);
    } else {
        // Сброс состояния змейки
        *snake = Snake(20, 20);
    }

    // Получаем окно и контейнер
    // Если указатель не инициализирован, создаём новую змейку
    if (snake == nullptr) {
        snake = new Snake(20, 20);  // Создаем новую змейку с начальным состоянием
        g_object_set_data(G_OBJECT(button), "snake", snake);
    } else {
        // Сброс состояния змейки
        *snake = Snake(20, 20);
    }

    // Получаем окно и контейнер
    GtkWidget *window = gtk_widget_get_toplevel(button);
    GtkWidget *box = gtk_widget_get_parent(button);

    // Удаляем кнопку и другие элементы
    GList *children = gtk_container_get_children(GTK_CONTAINER(box));
    for (GList *iter = children; iter != nullptr; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);
    // Удаляем кнопку и другие элементы
    GList *children = gtk_container_get_children(GTK_CONTAINER(box));
    for (GList *iter = children; iter != nullptr; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);

    // Создаем область рисования
    // Создаем область рисования
    GtkWidget *drawing_area = gtk_drawing_area_new();
    gtk_widget_set_size_request(drawing_area, 400, 400);
    gtk_widget_set_size_request(drawing_area, 400, 400);
    gtk_box_pack_start(GTK_BOX(box), drawing_area, TRUE, TRUE, 0);

    // Связываем объект Snake с областью рисования
    g_object_set_data(G_OBJECT(drawing_area), "snake", snake);

    Point* food = new Point(generateRandomFood(snake->getGridWidth(), snake->getGridHeight()));
    g_object_set_data(G_OBJECT(drawing_area), "food", food);

    Point* food = new Point(generateRandomFood(snake->getGridWidth(), snake->getGridHeight()));
    g_object_set_data(G_OBJECT(drawing_area), "food", food);

    g_signal_connect(drawing_area, "draw", G_CALLBACK(draw_callback), snake);
    g_timeout_add(200, update_snake, drawing_area);

    // Включаем поддержку нажатий клавиш для окна
    gtk_widget_add_events(window, GDK_KEY_PRESS_MASK);
    g_signal_connect(window, "key-press-event", G_CALLBACK(key_press_event), snake);

    gtk_widget_show_all(window);
}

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

    // Создаем метку "YOU'VE LOST" с большим размером шрифта и стилизацией
    GtkWidget *label = gtk_label_new("YOU'VE LOST!");

    // Создаем CSS для стилизации текста
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider,
        "label { "
        "font-size: 48px; "  // Устанавливаем размер шрифта
        "font-weight: bold; " // Делаем текст жирным
        "color: red; "        // Устанавливаем цвет текста (можно изменить)
        "text-transform: uppercase; "  // Преобразуем текст в верхний регистр
        "}", -1, NULL);

    // Получаем контекст стиля для метки и применяем CSS
    GtkStyleContext *context = gtk_widget_get_style_context(label);
    gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

    gtk_box_pack_start(GTK_BOX(box), label, TRUE, TRUE, 0);

    // Создаем кнопку для перезапуска игры
    GtkWidget *button = gtk_button_new_with_label("Restart Game");

    // Устанавливаем фиксированный размер кнопки
    gtk_widget_set_size_request(button, 100, 50);

    // Центрирование кнопки по горизонтали и вертикали
    gtk_widget_set_halign(button, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(button, GTK_ALIGN_CENTER);

    // Добавляем кнопку в контейнер
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);

    // Связываем змейку с кнопкой
    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(window), "snake"));
    g_object_set_data(G_OBJECT(button), "snake", snake);

    // Привязываем обработчик нажатия для кнопки
    g_signal_connect(button, "clicked", G_CALLBACK(start_game), snake);

    // Включаем поддержку нажатий клавиш для окна
    gtk_widget_add_events(window, GDK_KEY_PRESS_MASK);
    g_signal_connect(window, "key-press-event", G_CALLBACK(key_press_event), snake);

    gtk_widget_show_all(window);
}

void game_over(GtkWidget* drawing_area) {
    GtkWidget *window = gtk_widget_get_toplevel(drawing_area);
    GtkWidget *box = gtk_widget_get_parent(drawing_area);

    // Удаляем область рисования
    gtk_widget_destroy(drawing_area);

    // Удаляем старые сообщения "You've lost" и кнопки перед созданием новых
    GList *children = gtk_container_get_children(GTK_CONTAINER(box));
    for (GList *iter = children; iter != nullptr; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);

    // Создаем метку "You've lost"
    GtkWidget *label = gtk_label_new("You've lost");
    gtk_box_pack_start(GTK_BOX(box), label, TRUE, TRUE, 0);

    // Создаем кнопку для перезапуска игры
    GtkWidget *button = gtk_button_new_with_label("Restart Game");
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);

    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(window), "snake"));
    g_object_set_data(G_OBJECT(button), "snake", snake);

    g_signal_connect(button, "clicked", G_CALLBACK(start_game), snake);

    gtk_widget_show_all(window);
}


void activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window;
    GtkWidget *button;
    GtkWidget *box;

    // Создаем окно приложения
    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Snake Game");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 400);

    // Создаем вертикальный GtkBox
    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(window), box);

    // Создаем кнопку "Start Game"
    button = gtk_button_new_with_label("Start Game");
    
    // Устанавливаем фиксированный размер кнопки
    gtk_widget_set_size_request(button, 100, 50);

    // Центрирование кнопки по горизонтали и вертикали
    gtk_widget_set_halign(button, GTK_ALIGN_CENTER);  // Центрирование по горизонтали
    gtk_widget_set_valign(button, GTK_ALIGN_CENTER);  // Центрирование по вертикали

    // Добавляем кнопку в контейнер
    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);

    Snake* snake = new Snake(20, 20);
    g_object_set_data(G_OBJECT(button), "snake", snake);

    Snake* snake = new Snake(20, 20);
    g_object_set_data(G_OBJECT(button), "snake", snake);

    g_signal_connect(button, "clicked", G_CALLBACK(start_game), snake);

    gtk_widget_show_all(window);
    // Включаем поддержку нажатий клавиш для окна
    gtk_widget_add_events(window, GDK_KEY_PRESS_MASK);
    g_signal_connect(window, "key-press-event", G_CALLBACK(key_press_event), snake);

    gtk_widget_show_all(window);
}


int main(int argc, char **argv) {
    GtkApplication *app;
    int status;

    app = gtk_application_new("org.gtk.example", G_APPLICATION_DEFAULT_FLAGS);

    g_signal_connect(app, "activate", G_CALLBACK(activate), nullptr);
    g_signal_connect(app, "activate", G_CALLBACK(activate), nullptr);

    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}
