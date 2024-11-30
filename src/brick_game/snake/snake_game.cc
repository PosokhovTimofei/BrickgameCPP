#include "snake_game.h"
#include "../../gui/desktop/gui_interface.h"

namespace s21 {

int high_score = 0;
bool is_game_active = true;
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
    is_game_active = true;

    // Создаем новую змейку
    Snake* snake = new Snake(20, 20);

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
        "<span font='20' color='red'>Score: 4</span>");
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