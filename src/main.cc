#include "gui/desktop/gui_interface.h"
#include "brick_game/snake/snake_game.h"

namespace s21{
    int level = 1;
// Реализация функции
void update_score_label(GtkLabel *score_label, int score) {
    gchar *score_markup = g_markup_printf_escaped(
        "<span font='20' color='red'>Score: %d</span>", score);
    gtk_label_set_markup(score_label, score_markup);

    // Принудительное обновление метки
    gtk_widget_queue_draw(GTK_WIDGET(score_label));

    g_free(score_markup);
}


gboolean update_snake(gpointer data) {
    GtkWidget *widget = static_cast<GtkWidget*>(data);
    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(widget), "snake"));
    Point* food = static_cast<Point*>(g_object_get_data(G_OBJECT(widget), "food"));
    GtkLabel* score_label = GTK_LABEL(g_object_get_data(G_OBJECT(widget), "score_label"));
    GtkLabel* high_score_label = GTK_LABEL(g_object_get_data(G_OBJECT(widget), "high_score_label"));
    GtkLabel* level_label = GTK_LABEL(g_object_get_data(G_OBJECT(widget), "level_label"));

    if (!snake || !food) {
        g_print("Error: Snake or food data not found!\n");
        return FALSE;  // Останавливаем таймер, если данные не найдены
    }

    if (snake->checkCollision()) {
        if (snake->getLength() > high_score) {
            // Обновляем наивысший счет
            high_score = snake->getLength();
            save_high_score(high_score);

            // Обновляем метку наивысшего счета
            update_score_label(high_score_label, high_score);
        }

        game_over(widget);
        return FALSE;
    }

    snake->move();

    if (snake->checkFoodCollision(*food)) {
        int current_score = snake->getLength();
        gchar *score_text = g_strdup_printf("Score: %d", current_score);
        gtk_label_set_text(score_label, score_text);
        g_free(score_text);
        
        // Если клавиша W не нажата, увеличиваем уровень и меняем скорость на основе уровня
        if (!is_accelerated || is_accelerated) {
            if (current_score % 5 == 0 && level <= 10) {
                level++;
                normal_speed -= 11;  // Уменьшаем скорость с повышением уровня
                if (normal_speed <= 101) {  // Ограничиваем минимальную скорость
                    normal_speed = 101;
                }
                gchar* level_text = g_markup_printf_escaped("<span font='18' weight='bold' foreground='#800080'>Level: %d</span>", level);
                gtk_label_set_markup(GTK_LABEL(level_label), level_text);  // Обновляем текст с разметкой
                g_free(level_text);

                g_print("Level increased to %d, normal_speed set to %d\n", level, normal_speed);
                
                current_speed = normal_speed;  // Устанавливаем текущую скорость как нормальную
                if (!is_accelerated){
                restart_timer(widget);  // Перезапускаем таймер
               
                }
            }
        }
    

        // Обновляем метку текущего счета
        update_score_label(score_label, current_score);

        // Если текущий счет превысил наивысший, обновляем high score
        if (current_score > high_score) {
            high_score = current_score;

            // Обновляем метку наивысшего счета
            update_score_label(high_score_label, high_score);
        }

        snake->grow();
        *food = generateRandomFood(snake->getGridWidth(), snake->getGridHeight(), *snake);
    }

    gtk_widget_queue_draw(widget);
    return TRUE;  // Продолжаем работу таймера
}



void start_game(GtkWidget *button, gpointer data) {
    // Останавливаем предыдущий таймер, если он существует
    if (update_snake_timer_id != 0) {
        g_source_remove(update_snake_timer_id);
        update_snake_timer_id = 0;
    }

    // Создаем новую змейку
    Snake* snake = new Snake(20, 20);

    // Привязываем новую змейку к кнопке для доступа при перезапуске игры
    g_object_set_data(G_OBJECT(button), "snake", snake);

    GtkWidget *window = gtk_widget_get_toplevel(button);
    GtkWidget *box = gtk_widget_get_parent(button);

    // Удаляем все элементы интерфейса для обновления
    GList *children = gtk_container_get_children(GTK_CONTAINER(box));
    for (GList *iter = children; iter != nullptr; iter = iter->next) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(children);

    // Создаем метку для отображения счета
    GtkWidget *score_label = gtk_label_new(NULL);
    gchar *score_markup = g_markup_printf_escaped(
        "<span font='20' color='red'>Score: 0</span>");
    gtk_label_set_markup(GTK_LABEL(score_label), score_markup);
    g_free(score_markup);
    g_object_set_data(G_OBJECT(box), "score_label", score_label);
    gtk_box_pack_start(GTK_BOX(box), score_label, FALSE, FALSE, 0);

     // Создаем метку уровня и добавляем её в контейнер 
    GtkWidget* level_label = gtk_label_new(NULL);  // Устанавливаем NULL, так как текст будет установлен с помощью разметки
    gchar* level_text = g_markup_printf_escaped("<span font='18' weight='bold' foreground='#800080'>Level: 1</span>");  // 18 - размер шрифта, #800080 - фиолетовый цвет
    gtk_label_set_markup(GTK_LABEL(level_label), level_text);
    g_free(level_text);

    gtk_widget_set_halign(level_label, GTK_ALIGN_START);
    gtk_widget_set_valign(level_label, GTK_ALIGN_START);
    g_object_set_data(G_OBJECT(box), "level_label", level_label);  // Привязка метки уровня
    gtk_box_pack_start(GTK_BOX(box), level_label, FALSE, FALSE, 0);


    // Создаем метку для отображения наивысшего счета
    GtkWidget *high_score_label = gtk_label_new(NULL);
    gchar high_score_text[30];
    snprintf(high_score_text, sizeof(high_score_text), "High Score: %d", high_score);
    gchar *high_score_markup = g_markup_printf_escaped(
        "<span font='20' color='blue'>%s</span>", high_score_text);
    gtk_label_set_markup(GTK_LABEL(high_score_label), high_score_markup);
    g_free(high_score_markup);
    g_object_set_data(G_OBJECT(box), "high_score_label", high_score_label);
    gtk_box_pack_start(GTK_BOX(box), high_score_label, FALSE, FALSE, 0);

    // Создаем область рисования
    GtkWidget *drawing_area = gtk_drawing_area_new();
    gtk_widget_set_size_request(drawing_area, 800, 800);
    gtk_box_pack_start(GTK_BOX(box), drawing_area, TRUE, TRUE, 0);

    // Привязываем объекты `snake` и `food` к области рисования
    g_object_set_data(G_OBJECT(drawing_area), "snake", snake);

    // Создаем еду и привязываем её
    Point* food = new Point(generateRandomFood(snake->getGridWidth(), snake->getGridHeight(), *snake));
    g_object_set_data(G_OBJECT(drawing_area), "food", food);

    // Привязываем метки к области рисования для доступа при обновлении
    g_object_set_data(G_OBJECT(drawing_area), "score_label", score_label);
    g_object_set_data(G_OBJECT(drawing_area), "high_score_label", high_score_label);
    g_object_set_data(G_OBJECT(drawing_area), "level_label", level_label);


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



// Функция для перезапуска игры
void restart_game(GtkWidget *widget, gpointer data) {
    
    GtkApplication *app = static_cast<GtkApplication*>(data);
    GtkWidget *window = gtk_widget_get_toplevel(widget);

    // Закрываем текущее окно
    gtk_widget_destroy(window);

    // Вызываем активацию приложения заново, чтобы пересоздать окно с начальным состоянием
    activate(app, nullptr);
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

    // Получаем объект приложения
    GtkApplication *app = static_cast<GtkApplication*>(g_object_get_data(G_OBJECT(window), "app"));

    // Устанавливаем связь для перезапуска игры
    g_signal_connect(button, "clicked", G_CALLBACK(restart_game), app);

    gtk_widget_show_all(window);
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

    // Создаем кнопку для перезапуска игры
    GtkWidget *button = gtk_button_new_with_label("Restart Game");
    gtk_widget_set_size_request(button, 100, 50);
    gtk_widget_set_halign(button, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(button, GTK_ALIGN_CENTER);

    gtk_box_pack_start(GTK_BOX(box), button, TRUE, TRUE, 0);

    // Получаем объект приложения
    GtkApplication *app = static_cast<GtkApplication*>(g_object_get_data(G_OBJECT(window), "app"));

    // Устанавливаем связь для перезапуска игры
    g_signal_connect(button, "clicked", G_CALLBACK(restart_game), app);

    gtk_widget_show_all(window);
}
}


// Главная функция
int main(int argc, char **argv) {
    GtkApplication *app;
    int status;

    app = gtk_application_new("org.gtk.example", G_APPLICATION_FLAGS_NONE);
    g_signal_connect(app, "activate", G_CALLBACK(s21::activate), nullptr);

    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}
