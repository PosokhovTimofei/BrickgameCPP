#include "snake_game.h"
#include "../../gui/desktop/gui_interface.h"

namespace s21 {

gboolean update_snake(gpointer data) {
    GtkWidget *widget = static_cast<GtkWidget*>(data);
    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(widget), "snake"));
    Point* food = static_cast<Point*>(g_object_get_data(G_OBJECT(widget), "food"));
    GtkLabel* score_label = GTK_LABEL(g_object_get_data(G_OBJECT(widget), "score_label"));
    GtkLabel* high_score_label = GTK_LABEL(g_object_get_data(G_OBJECT(widget), "high_score_label"));
    GtkLabel* level_label = GTK_LABEL(g_object_get_data(G_OBJECT(widget), "level_label"));

    // Проверка на столкновение
    if (check_collision(snake, widget, high_score_label)) {
        return FALSE; // Окончание игры
    }

    // Перемещаем змейку
    snake->move();

    // Проверка на столкновение с едой
    if (snake->checkFoodCollision(*food)) {
        handle_food_collision(snake, food, score_label, high_score_label, level_label, widget);
    }

    gtk_widget_queue_draw(widget); // Обновляем отрисовку
    return TRUE;  // Продолжаем работу таймера
}

bool check_collision(Snake* snake, GtkWidget* widget, GtkLabel* high_score_label) {
    if (snake->checkCollision()) {
        int current_score = snake->getLength();
        
        // Обновляем наивысший счет, если нужно
        if (current_score > high_score) {
            high_score = current_score;
            save_high_score(high_score);
            update_score_label(high_score_label, high_score);
        }

        game_over(widget); // Заканчиваем игру
        return true;
    }
    return false;
}

void handle_food_collision(Snake* snake, Point* food, GtkLabel* score_label, GtkLabel* high_score_label, GtkLabel* level_label, GtkWidget* widget) {
    int current_score = snake->getLength();
    
    // Обновляем текущий счет
    gchar *score_text = g_strdup_printf("Score: %d", current_score);
    gtk_label_set_text(score_label, score_text);
    g_free(score_text);

    // Увеличиваем уровень и изменяем скорость
    if (current_score % 5 == 0 && level <= 10) {
        level++;
        normal_speed -= 11;  // Уменьшаем скорость с повышением уровня
        if (normal_speed <= 101) {  // Ограничиваем минимальную скорость
            normal_speed = 101;
        }
        update_level_label(level_label); // Обновляем уровень
        current_speed = normal_speed;  // Обновляем текущую скорость
        restart_timer_if_needed(widget); // Перезапускаем таймер
    }

    // Обновляем счет
    update_score_label(score_label, current_score);

    // Если текущий счет превысил наивысший, обновляем high score
    if (current_score > high_score) {
        high_score = current_score;
        update_score_label(high_score_label, high_score);
    }

    // Увеличиваем змейку
    snake->grow();

    // Генерируем новую еду
    *food = generateRandomFood(snake->getGridWidth(), snake->getGridHeight(), *snake);
}

void update_level_label(GtkLabel* level_label) {
    gchar* level_text = g_markup_printf_escaped("<span font='18' weight='bold' foreground='#800080'>Level: %d</span>", level);
    gtk_label_set_markup(level_label, level_text);
    g_free(level_text);
}

void restart_timer_if_needed(GtkWidget* widget) {
    if (!is_accelerated) {
        restart_timer(widget); // Перезапуск таймера
    }
}



void start_game(GtkWidget *button, gpointer data) {
    is_game_active = true;

    // Создаем новую змейку
    Snake* snake = new Snake(20, 20);

    GtkWidget *window = gtk_widget_get_toplevel(button);
    GtkWidget *box = gtk_widget_get_parent(button);

    // Очищаем старый интерфейс
    clear_interface(box);

    // Создаем и отображаем метки
    GtkWidget *score_label = create_score_label(box);
    GtkWidget *level_label = create_level_label(box);
    GtkWidget *high_score_label = create_high_score_label(box);

    // Создаем область рисования и привязываем к ней данные
    GtkWidget *drawing_area = create_drawing_area(box, snake);

    // Привязываем объекты snake и food
    Point* food = new Point(generateRandomFood(snake->getGridWidth(), snake->getGridHeight(), *snake));
    g_object_set_data(G_OBJECT(drawing_area), "food", food);

    // Привязываем метки к области рисования
    g_object_set_data(G_OBJECT(drawing_area), "score_label", score_label);
    g_object_set_data(G_OBJECT(drawing_area), "high_score_label", high_score_label);
    g_object_set_data(G_OBJECT(drawing_area), "level_label", level_label);

    // Устанавливаем начальную скорость
    current_speed = normal_speed;

    // Настроим таймер и события
    setup_game(window, drawing_area, snake);
}

void clear_interface(GtkWidget *box) {
    // Удаляем все элементы интерфейса для обновления
    GList *children = gtk_container_get_children(GTK_CONTAINER(box));
    for (GList *iter = children; iter != nullptr; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);
}

GtkWidget* create_score_label(GtkWidget *box) {
    GtkWidget *score_label = gtk_label_new(NULL);
    gchar *score_markup = g_markup_printf_escaped("<span font='20' color='red'>Score: 4</span>");
    gtk_label_set_markup(GTK_LABEL(score_label), score_markup);
    g_free(score_markup);
    g_object_set_data(G_OBJECT(box), "score_label", score_label);
    gtk_box_pack_start(GTK_BOX(box), score_label, FALSE, FALSE, 0);
    return score_label;
}

GtkWidget* create_level_label(GtkWidget *box) {
    GtkWidget *level_label = gtk_label_new(NULL);
    gchar *level_text = g_markup_printf_escaped("<span font='18' weight='bold' foreground='#800080'>Level: 1</span>");
    gtk_label_set_markup(GTK_LABEL(level_label), level_text);
    g_free(level_text);

    gtk_widget_set_halign(level_label, GTK_ALIGN_START);
    gtk_widget_set_valign(level_label, GTK_ALIGN_START);
    g_object_set_data(G_OBJECT(box), "level_label", level_label);
    gtk_box_pack_start(GTK_BOX(box), level_label, FALSE, FALSE, 0);

    return level_label;
}

GtkWidget* create_high_score_label(GtkWidget *box) {
    GtkWidget *high_score_label = gtk_label_new(NULL);
    gchar high_score_text[30];
    snprintf(high_score_text, sizeof(high_score_text), "High Score: %d", high_score);
    gchar *high_score_markup = g_markup_printf_escaped("<span font='20' color='blue'>%s</span>", high_score_text);
    gtk_label_set_markup(GTK_LABEL(high_score_label), high_score_markup);
    g_free(high_score_markup);
    g_object_set_data(G_OBJECT(box), "high_score_label", high_score_label);
    gtk_box_pack_start(GTK_BOX(box), high_score_label, FALSE, FALSE, 0);

    return high_score_label;
}

GtkWidget* create_drawing_area(GtkWidget *box, Snake* snake) {
    GtkWidget *drawing_area = gtk_drawing_area_new();
    gtk_widget_set_size_request(drawing_area, 800, 800);
    gtk_box_pack_start(GTK_BOX(box), drawing_area, TRUE, TRUE, 0);

    // Привязываем объект snake к области рисования
    g_object_set_data(G_OBJECT(drawing_area), "snake", snake);

    return drawing_area;
}

void setup_game(GtkWidget *window, GtkWidget *drawing_area, Snake* snake) {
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

    is_game_active = false;

    // Удаляем область рисования
    gtk_widget_destroy(drawing_area);

    // Удаляем старые виджеты (если они есть)
    GList *children = gtk_container_get_children(GTK_CONTAINER(box));
    for (GList *iter = children; iter != nullptr; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);

    // Создаем метку "YOU'VE LOST!"
    GtkWidget *label = gtk_label_new("YOU'VE LOST!");

    // Применяем стиль для текста
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider,
        "label { "
        "font-size: 48px; "
        "font-weight: bold; "
        "color: red; "
        "}", -1, NULL);

    GtkStyleContext *context = gtk_widget_get_style_context(label);
    gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

    gtk_box_pack_start(GTK_BOX(box), label, TRUE, TRUE, 0);

    gtk_widget_show_all(window);

    // Получаем указатель на приложение
    GtkApplication *app = static_cast<GtkApplication*>(g_object_get_data(G_OBJECT(window), "app"));

    // Функция завершения приложения с задержкой
    auto delayed_quit = [](gpointer app_ptr) -> gboolean {
        g_application_quit(G_APPLICATION(app_ptr));
        return FALSE; // Таймер должен сработать только один раз
    };

    // Устанавливаем таймер на 1 секунду
    g_timeout_add(1000, delayed_quit, app);
    update_snake_timer_id = 0;
}




// Основная функция активации приложения
void activate(GtkApplication *app, gpointer user_data) {
    load_high_score();
    GtkWidget *window;
    GtkWidget *button;
    GtkWidget *box;

    // Создаем окно приложения
    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Snake Game");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 400);

    // Сохраняем указатель на объект приложения
    g_object_set_data(G_OBJECT(window), "app", app);

    // Создаем контейнер
    box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(window), box);

    // Создаем кнопку "Start Game"
    button = gtk_button_new_with_label("Start Game");
    gtk_widget_set_size_request(button, 100, 50);
    gtk_widget_set_halign(button, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(button, GTK_ALIGN_CENTER);

    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);

    g_signal_connect(button, "clicked", G_CALLBACK(start_game), nullptr);

    gtk_widget_show_all(window);
}

void game_won(GtkWidget* drawing_area) {
    GtkWidget *window = gtk_widget_get_toplevel(drawing_area);
    GtkWidget *box = gtk_widget_get_parent(drawing_area);

    // Удаляем область рисования
    if (drawing_area && GTK_IS_WIDGET(drawing_area)) {
        gtk_widget_destroy(drawing_area);
    }

    // Удаляем старые виджеты (если они есть)
    GList *children = gtk_container_get_children(GTK_CONTAINER(box));
    for (GList *iter = children; iter != nullptr; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);

    // Создаем метку "YOU WON!"
    GtkWidget *label = gtk_label_new("YOU WON!");

    // Применяем стиль для текста
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider,
        "label { "
        "font-size: 48px; "
        "font-weight: bold; "
        "color: green; "
        "}", -1, NULL);

    GtkStyleContext *context = gtk_widget_get_style_context(label);
    gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

    gtk_box_pack_start(GTK_BOX(box), label, TRUE, TRUE, 0);

    gtk_widget_show_all(window);
}
}