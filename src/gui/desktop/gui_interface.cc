#include "gui_interface.h"
#include "../../brick_game/snake/snake_game.h"

namespace s21{
    
guint update_snake_timer_id = 0;

void update_level_label(GtkLabel* level_label) {
    gchar* level_text = g_markup_printf_escaped("<span font='18' weight='bold' foreground='#800080'>Level: %d</span>", level);
    gtk_label_set_markup(level_label, level_text);
    g_free(level_text);
}

void draw_boundary(cairo_t *cr, int width) {
    cairo_set_source_rgb(cr, 0, 0, 0);  // Черный цвет
    cairo_set_line_width(cr, 2);  // Ширина линии в 2 пикселя
    cairo_move_to(cr, 0, 0);  // Начало линии (левый верхний угол)
    cairo_line_to(cr, width, 0);  // Конец линии (правый верхний угол)
    cairo_stroke(cr);  // Отрисовываем линию
}

void draw_snake_body(cairo_t *cr, const std::vector<Point>& body, double blockWidth, double blockHeight) {
    // Создаем градиент для змейки
    cairo_pattern_t* gradient = cairo_pattern_create_linear(0, 0, blockWidth * body.size(), blockHeight * body.size());
    cairo_pattern_add_color_stop_rgb(gradient, 0, 0.0, 1.0, 0.0);  // Светло-зеленый для головы
    cairo_pattern_add_color_stop_rgb(gradient, 1, 0.0, 0.5, 0.0);  // Темно-зеленый для хвоста

    // Устанавливаем градиент для тела змейки
    cairo_set_source(cr, gradient);
    cairo_set_line_width(cr, blockWidth * 0.8);  // Толщина тела змейки

    // Рисуем тело змейки как плавную линию
    cairo_move_to(cr, body[0].x * blockWidth + blockWidth / 2, body[0].y * blockHeight + blockHeight / 2);  // Начало — голова
    for (std::size_t i = 1; i < body.size(); ++i) {
        cairo_line_to(cr, body[i].x * blockWidth + blockWidth / 2, body[i].y * blockHeight + blockHeight / 2);
    }
    cairo_stroke(cr);  // Рисуем линию, которая соединяет сегменты змейки

    cairo_pattern_destroy(gradient);  // Освобождаем память, выделенную для градиента
}

void draw_snake_head(cairo_t *cr, const Point& head, double blockWidth, double blockHeight) {
    // Рисуем голову змейки как круг
    cairo_arc(cr, head.x * blockWidth + blockWidth / 2, head.y * blockHeight + blockHeight / 2, blockWidth / 2, 0, 2 * M_PI);
    cairo_fill(cr);

    // Добавляем глаза
    double eyeRadius = blockWidth / 6;
    double eyeOffsetX = blockWidth / 4;
    double eyeOffsetY = blockHeight / 4;
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);  // Белый цвет для глаз
    cairo_arc(cr, head.x * blockWidth + eyeOffsetX, head.y * blockHeight + eyeOffsetY, eyeRadius, 0, 2 * M_PI);
    cairo_fill(cr);
    cairo_arc(cr, (head.x + 1) * blockWidth - eyeOffsetX, head.y * blockHeight + eyeOffsetY, eyeRadius, 0, 2 * M_PI);
    cairo_fill(cr);

    // Добавляем зрачки
    cairo_set_source_rgb(cr, 0.0, 0.0, 0.0);  // Черный цвет
    cairo_arc(cr, head.x * blockWidth + eyeOffsetX, head.y * blockHeight + eyeOffsetY, eyeRadius / 2, 0, 2 * M_PI);
    cairo_fill(cr);
    cairo_arc(cr, (head.x + 1) * blockWidth - eyeOffsetX, head.y * blockHeight + eyeOffsetY, eyeRadius / 2, 0, 2 * M_PI);
    cairo_fill(cr);
}

void draw_food(cairo_t *cr, Point* food, double blockWidth, double blockHeight) {
    if (food) {
        double foodX = food->x * blockWidth + blockWidth / 2;
        double foodY = food->y * blockHeight + blockHeight / 2;

        // Рисуем яблоко как красный круг
        cairo_set_source_rgb(cr, 1.0, 0.0, 0.0);  // Красный цвет для яблока
        cairo_arc(cr, foodX, foodY, blockWidth / 2, 0, 2 * M_PI);
        cairo_fill(cr);

        // Добавляем стебель
        cairo_set_source_rgb(cr, 0.5, 0.25, 0.0);  // Коричневый цвет для стебля
        cairo_set_line_width(cr, blockWidth / 10);
        cairo_move_to(cr, foodX, foodY - blockHeight / 2);  // Начало стебля
        cairo_line_to(cr, foodX, foodY - blockHeight / 2 - blockHeight / 5);  // Конец стебля
        cairo_stroke(cr);

        // Добавляем листок
        cairo_set_source_rgb(cr, 0.0, 1.0, 0.0);  // Зеленый цвет для листка
        cairo_move_to(cr, foodX, foodY - blockHeight / 2);  // Основа листка
        cairo_line_to(cr, foodX + blockWidth / 4, foodY - blockHeight / 2 - blockHeight / 4);  // Вершина
        cairo_line_to(cr, foodX - blockWidth / 4, foodY - blockHeight / 2 - blockHeight / 4);  // Другой край
        cairo_fill(cr);
    }
}

gboolean draw_callback(GtkWidget *widget, cairo_t *cr, gpointer data) {
    Snake* snake = static_cast<Snake*>(data);

    Point* food = static_cast<Point*>(g_object_get_data(G_OBJECT(widget), "food"));

    GtkAllocation allocation;
    gtk_widget_get_allocation(widget, &allocation);
    int width = allocation.width;
    int height = allocation.height;

    int gridWidth = snake->getGridWidth();
    int gridHeight = snake->getGridHeight();

    double blockWidth = static_cast<double>(width) / gridWidth;
    double blockHeight = static_cast<double>(height) / gridHeight;

    const std::vector<Point>& body = snake->getBody();

    // Отрисовка верхней границы
    draw_boundary(cr, width);

    // Отрисовка змейки
    draw_snake_body(cr, body, blockWidth, blockHeight);

    // Отрисовка головы змейки
    const Point& head = body[0];
    draw_snake_head(cr, head, blockWidth, blockHeight);

    // Отрисовка еды
    draw_food(cr, food, blockWidth, blockHeight);

    return FALSE;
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

void update_score_label(GtkLabel *score_label, int score) {
    gchar *score_markup = g_markup_printf_escaped(
        "<span font='20' color='red'>Score: %d</span>", score);
    gtk_label_set_markup(score_label, score_markup);

    // Принудительное обновление метки
    gtk_widget_queue_draw(GTK_WIDGET(score_label));

    g_free(score_markup);
}

GtkWidget* create_window(GtkApplication *app, Snake* snake) {
    GtkWidget *window;     
    GtkWidget *drawing_area;

    window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Snake Game");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 400);

    drawing_area = gtk_drawing_area_new();
    gtk_widget_set_size_request(drawing_area, 400, 400);

    // Добавляем область отрисовки в контейнер окна
    gtk_container_add(GTK_CONTAINER(window), drawing_area);

    // Подключаем сигнал для отрисовки
    g_signal_connect(G_OBJECT(drawing_area), "draw", G_CALLBACK(draw_callback), snake);

    // Подключаем обработчик нажатия клавиш
    g_signal_connect(window, "key-press-event", G_CALLBACK(key_press_event), snake);

    gtk_widget_show_all(window);  // Показываем все виджеты окна
    return window;
}

gboolean key_press_event(GtkWidget *widget, GdkEventKey *event, gpointer data) {
    // Проверяем, активна ли игра
    if (!s21::is_game_active) {
        return FALSE; // Игнорируем нажатия клавиш
    }
    
    GtkWidget *drawing_area = static_cast<GtkWidget*>(data);
    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(drawing_area), "snake"));

    switch (event->keyval) {
        case GDK_KEY_Up:
            snake->setDirection(UP);
            break;
        case GDK_KEY_Down:
            snake->setDirection(DOWN);
            break;
        case GDK_KEY_Left:
            snake->setDirection(LEFT);
            break;
        case GDK_KEY_Right:
            snake->setDirection(RIGHT);
            break;
        case GDK_KEY_w:
            
            if (!is_accelerated) {
                is_accelerated = true;
                current_speed = accelerated_speed;
                restart_timer(drawing_area);
            }
            break;
    }
    return FALSE;
}

void restart_timer(GtkWidget *widget) {
    if (update_snake_timer_id != 0) {
        if (g_source_remove(update_snake_timer_id)) {
            update_snake_timer_id = 0; // Сбрасываем ID после удаления
            // Запускаем новый таймер
            update_snake_timer_id = g_timeout_add(current_speed, update_snake, widget);
        }
    }
}

gboolean key_release_event(GtkWidget *widget, GdkEventKey *event, gpointer data) {
    GtkWidget *drawing_area = static_cast<GtkWidget*>(data);
    if (event->keyval == GDK_KEY_w) {
        if (is_accelerated) {
            is_accelerated = false;
            current_speed = normal_speed;
            restart_timer(drawing_area);
        }
    }
    return FALSE;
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
}