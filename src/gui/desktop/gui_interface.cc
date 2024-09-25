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

// Функция обратного вызова для отрисовки
gboolean draw_callback(GtkWidget *widget, cairo_t *cr, gpointer data) {
    Snake* snake = static_cast<Snake*>(data);

    // Получаем размер области отрисовки
    GtkAllocation allocation;
    gtk_widget_get_allocation(widget, &allocation);
    int width = allocation.width;
    int height = allocation.height;

    int gridWidth = snake->getGridWidth();
    int gridHeight = snake->getGridHeight();

    // Вычисляем размер одного сегмента змейки
    double blockWidth = static_cast<double>(width) / gridWidth;
    double blockHeight = static_cast<double>(height) / gridHeight;

    // Устанавливаем цвет для рисования змейки
    cairo_set_source_rgb(cr, 0.0, 1.0, 0.0);  // Зеленый цвет для змейки

    // Рисуем тело змейки
    const std::vector<Point>& body = snake->getBody();
    for (const Point& segment : body) {
        double x = segment.x * blockWidth;
        double y = segment.y * blockHeight;
        cairo_rectangle(cr, x, y, blockWidth, blockHeight);
        cairo_fill(cr);
    }

    return FALSE;  // Возвращаем FALSE, чтобы указать, что обработка сигнала завершена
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

