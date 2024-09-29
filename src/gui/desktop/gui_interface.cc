#include "gui_interface.h"
#include "../../brick_game/snake/snake_game.h"

// Обработчик нажатия клавиш
gboolean key_press_event(GtkWidget *widget, GdkEventKey *event, gpointer data) {
    Snake* snake = static_cast<Snake*>(data);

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
    }
    return FALSE;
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

    // Создаём градиент для змейки
    cairo_pattern_t* gradient = cairo_pattern_create_linear(0, 0, width, height);
    cairo_pattern_add_color_stop_rgb(gradient, 0, 0.0, 1.0, 0.0);  // Светло-зелёный для головы
    cairo_pattern_add_color_stop_rgb(gradient, 1, 0.0, 0.5, 0.0);  // Тёмно-зелёный для хвоста

    // Устанавливаем градиент для тела змейки
    cairo_set_source(cr, gradient);
    cairo_set_line_width(cr, blockWidth * 0.8);  // Толщина тела змейки

    // Рисуем тело змейки как плавную линию
    cairo_move_to(cr, body[0].x * blockWidth + blockWidth / 2, body[0].y * blockHeight + blockHeight / 2);  // Начало — голова

    for (size_t i = 1; i < body.size(); ++i) {
        cairo_line_to(cr, body[i].x * blockWidth + blockWidth / 2, body[i].y * blockHeight + blockHeight / 2);
    }

    cairo_stroke(cr);  // Рисуем линию, которая соединяет сегменты змейки

    // Рисуем голову (выделим её отдельно)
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
    cairo_set_source_rgb(cr, 0.0, 0.0, 0.0);  // Чёрный цвет
    cairo_arc(cr, head.x * blockWidth + eyeOffsetX, head.y * blockHeight + eyeOffsetY, eyeRadius / 2, 0, 2 * M_PI);
    cairo_fill(cr);
    cairo_arc(cr, (head.x + 1) * blockWidth - eyeOffsetX, head.y * blockHeight + eyeOffsetY, eyeRadius / 2, 0, 2 * M_PI);
    cairo_fill(cr);

    // Еда (цветок)
    if (food) {
        double foodX = food->x * blockWidth + blockWidth / 2;
        double foodY = food->y * blockHeight + blockHeight / 2;

        // Рисуем центр цветка (жёлтый круг)
        cairo_set_source_rgb(cr, 1.0, 1.0, 0.0);  // Жёлтый цвет для центра
        cairo_arc(cr, foodX, foodY, blockWidth / 4, 0, 2 * M_PI);
        cairo_fill(cr);

        // Рисуем лепестки (красные эллипсы вокруг центра)
        cairo_set_source_rgb(cr, 0.0, 0.0, 1.0);  // Красный цвет для лепестков
        for (int i = 0; i < 5; ++i) {
            double angle = i * 2 * M_PI / 5;  // Угол для каждого лепестка (5 лепестков)
            double petalX = foodX + cos(angle) * blockWidth / 2;
            double petalY = foodY + sin(angle) * blockHeight / 2;

            cairo_save(cr);  // Сохраняем текущее состояние контекста
            cairo_translate(cr, petalX, petalY);
            cairo_rotate(cr, angle);

            cairo_scale(cr, 1.5, 1);  // Делаем эллипсы (лепестки)
            cairo_arc(cr, 0, 0, blockWidth / 6, 0, 2 * M_PI);  // Рисуем эллипс
            cairo_restore(cr);  // Восстанавливаем исходное состояние
            cairo_fill(cr);
        }
    }

    // Завершаем использование градиента
    cairo_pattern_destroy(gradient);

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

