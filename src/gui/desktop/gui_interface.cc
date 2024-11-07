#include "gui_interface.h"
#include "../../brick_game/snake/snake_game.h"

namespace s21{
int current_speed = 200;         // Начальное значение скорости в миллисекундах
int normal_speed = 200;          // Обычная скорость
int accelerated_speed = 90;     // Ускоренная скорость при нажатии W
bool is_accelerated = false;     // Флаг ускорения
guint update_snake_timer_id = 0;

gboolean key_press_event(GtkWidget *widget, GdkEventKey *event, gpointer data) {
    GtkWidget *drawing_area = static_cast<GtkWidget*>(data);
    Snake* snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(drawing_area), "snake"));

    if (!snake) {
        g_print("Error: Snake data not found!\n");
        return FALSE;
    }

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
    
if (!G_IS_OBJECT(widget)) {
    g_print("Error: Invalid object passed to g_object_get_data\n");
      // Останавливаем таймер или дальнейшую обработку
}

Snake *snake = static_cast<Snake*>(g_object_get_data(G_OBJECT(widget), "snake"));
Point *food = static_cast<Point*>(g_object_get_data(G_OBJECT(widget), "food"));

if (!snake || !food) {
    g_print("Error: Snake or food data not found before restarting the timer!\n");
    
}


    if (update_snake_timer_id != 0) {
        g_source_remove(update_snake_timer_id);
        update_snake_timer_id = 0;
    }
    
    update_snake_timer_id = g_timeout_add(current_speed, update_snake, widget);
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

gboolean draw_callback(GtkWidget *widget, cairo_t *cr, gpointer data) {
    Snake* snake = static_cast<Snake*>(data);
    if (!snake) {
        g_print("Error: Snake data not found!\n");
        return FALSE;
    }

    Point* food = static_cast<Point*>(g_object_get_data(G_OBJECT(widget), "food"));
    if (!food) {
        g_print("Error: Food data not found!\n");
        return FALSE;
    }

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
    cairo_set_source_rgb(cr, 0, 0, 0); // Черный цвет
    cairo_set_line_width(cr, 2); // Ширина линии в 2 пикселя
    cairo_move_to(cr, 0, 0); // Начало линии (левый верхний угол)
    cairo_line_to(cr, width, 0); // Конец линии (правый верхний угол)
    cairo_stroke(cr); // Отрисовываем линию

    // Создаем градиент для змейки
    cairo_pattern_t* gradient = cairo_pattern_create_linear(0, 0, width, height);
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

    // Рисуем голову
    const Point& head = body[0];
    cairo_arc(cr, head.x * blockWidth + blockWidth / 2, head.y * blockHeight + blockHeight / 2, blockWidth / 2, 0, 2 * M_PI);
    cairo_fill(cr);

    // Добавляем глаза на голову змейки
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

    // Еда (яблоко)
    if (food) {
        double foodX = food->x * blockWidth + blockWidth / 2;
        double foodY = food->y * blockHeight + blockHeight / 2;

        // Рисуем яблоко как красный круг
        cairo_set_source_rgb(cr, 1.0, 0.0, 0.0);  // Красный цвет для яблока
        cairo_arc(cr, foodX, foodY, blockWidth / 2, 0, 2 * M_PI);
        cairo_fill(cr);

        // Добавляем стебель (коричневая линия)
        cairo_set_source_rgb(cr, 0.5, 0.25, 0.0);  // Коричневый цвет для стебля
        cairo_set_line_width(cr, blockWidth / 10);
        cairo_move_to(cr, foodX, foodY - blockHeight / 2);  // Начало стебля
        cairo_line_to(cr, foodX, foodY - blockHeight / 2 - blockHeight / 5);  // Конец стебля
        cairo_stroke(cr);

        // Добавляем листок (зеленый треугольник)
        cairo_set_source_rgb(cr, 0.0, 1.0, 0.0);  // Зеленый цвет для листка
        cairo_move_to(cr, foodX, foodY - blockHeight / 2);  // Основа листка
        cairo_line_to(cr, foodX + blockWidth / 4, foodY - blockHeight / 2 - blockHeight / 4);  // Вершина
        cairo_line_to(cr, foodX - blockWidth / 4, foodY - blockHeight / 2 - blockHeight / 4);  // Другой край
        cairo_fill(cr);
    }

    cairo_pattern_destroy(gradient);  // Освобождаем память, выделенную для градиента
    return FALSE;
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

void load_high_score() {
    std::ifstream infile("highscore.txt");
    if (infile.is_open()) {
        infile >> high_score;
        infile.close();
    }
}

// Функция для сохранения рекорда в файл
void save_high_score(int score) {
    std::ofstream outfile("highscore.txt");
    if (outfile.is_open()) {
        outfile << score;
        outfile.close();
    }
}
}