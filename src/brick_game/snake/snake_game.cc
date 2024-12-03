#include "snake_game.h"
#include "../../gui/desktop/gui_interface.h"

namespace s21 {

int high_score = 0;
bool is_game_active = true;
int level = 1;
int current_speed = 200;         // Начальное значение скорости в миллисекундах
int normal_speed = 200;          // Обычная скорость
int accelerated_speed = 90;     // Ускоренная скорость при нажатии W
bool is_accelerated = false;     // Флаг ускорения
guint update_snake_timer_id = 0;

// Реализация функции
void update_score_label(GtkLabel *score_label, int score) {
    gchar *score_markup = g_markup_printf_escaped(
        "<span font='20' color='red'>Score: %d</span>", score);
    gtk_label_set_markup(score_label, score_markup);

    // Принудительное обновление метки
    gtk_widget_queue_draw(GTK_WIDGET(score_label));

    g_free(score_markup);
}


int Snake::getLength() const {
    return body.size();  // Предполагается, что body — это контейнер, содержащий сегменты змейки
}


Snake::Snake(int gridWidth, int gridHeight)
    : gridWidth(gridWidth), gridHeight(gridHeight), direction(Direction::RIGHT), isAlive(true) {
    
    int initialLength = 5;
    int startX = gridWidth / 2;
    int startY = gridHeight / 2;

    for (int i = 0; i < initialLength; ++i) {
        body.push_back(Point{startX - i, startY});
    }
}

void Snake::move() {
    Point newHead = body[0];

    switch (direction) {
        case Direction::UP:
            newHead.y -= 1;
            break;
        case Direction::DOWN:
            newHead.y += 1;
            break;
        case Direction::LEFT:
            newHead.x -= 1;
            break;
        case Direction::RIGHT:
            newHead.x += 1;
            break;
    }

    // Перемещаем змею
    body.insert(body.begin(), newHead);  // Новая голова
    body.pop_back();  // Удаляем последний элемент (хвост)
}

void Snake::setDirection(Direction newDirection) {
    // Проверяем, чтобы змейка не разворачивалась на 180 градусов
     if ((direction == UP && newDirection != DOWN) ||
         (direction == DOWN && newDirection != UP) ||
         (direction == LEFT && newDirection != RIGHT) ||
         (direction == RIGHT && newDirection != LEFT)) {
        direction = newDirection;
    }
}

void Snake::grow() {
    body.push_back(body.back());  // Добавляем сегмент к змейке, копируя последний элемент
}

bool Snake::checkCollision() {
    const Point& head = body[0];
    // Проверка на столкновение с границами
    if (head.x < 0 || head.x >= gridWidth || head.y < 0 || head.y >= gridHeight)
        return true;

    // Проверка на столкновение с телом
    for (std::size_t i = 1; i < body.size(); ++i) {
        if (head.x == body[i].x && head.y == body[i].y)
            return true;
    }
    return false;
}

const std::vector<Point>& Snake::getBody() const {
    return body;
}

int Snake::getGridWidth() const {
    return gridWidth;
}

int Snake::getGridHeight() const {
    return gridHeight;
}

bool Snake::checkFoodCollision(Point food) {
    // Проверка, совпадает ли координата головы змейки с координатами еды
    const Point& head = body[0];
    return (head.x == food.x && head.y == food.y);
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

Point generateRandomFood(int gridWidth, int gridHeight, const Snake& snake) {
    Point food;
    bool isOnSnake = true;

    // Продолжаем генерировать еду, пока она не окажется на пустом месте
    while (isOnSnake) {
        food.x = rand() % gridWidth;
        food.y = rand() % gridHeight;

        // Предполагаем, что еда на пустом месте
        isOnSnake = false;

        // Проверяем, находится ли еда на теле змейки
        for (const Point& segment : snake.getBody()) {
            if (segment.x == food.x && segment.y == food.y) {
                isOnSnake = true;
                break;
            }
        }
    }

    return food;
}
}