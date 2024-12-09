#include <gtest/gtest.h>
#include "../brick_game/snake/snake_game.h"
// #include "../gui/desktop/gui_interface.h"

namespace s21 {

// Тест загрузки и сохранения high_score
TEST(SnakeGameTest, LoadAndSaveHighScore) {
    save_high_score(42);
    load_high_score();
    ASSERT_EQ(high_score, 42);
}

// Тест конструктора Snake
TEST(SnakeGameTest, SnakeInitialization) {
    Snake snake(10, 10);
    ASSERT_EQ(snake.getLength(), 5);
    ASSERT_EQ(snake.getBody().size(), 5);
    ASSERT_EQ(snake.getGridWidth(), 10);
    ASSERT_EQ(snake.getGridHeight(), 10);
}

// Тест движения змеи
TEST(SnakeGameTest, SnakeMove) {
    Snake snake(10, 10);
    snake.move();
    const auto& body = snake.getBody();
    ASSERT_EQ(body[0].x, body[1].x + 1);  // Голова переместилась вправо
}

// Тест смены направления
TEST(SnakeGameTest, SnakeChangeDirection) {
    Snake snake(10, 10);
    snake.setDirection(UP);
    snake.move();
    ASSERT_EQ(snake.getBody()[0].y, snake.getBody()[1].y - 1); // Проверяем движение вверх
}

// Тест столкновений с границами
TEST(SnakeGameTest, SnakeBorderCollision) {
    Snake snake(5, 5);
    snake.setDirection(UP);
    for (int i = 0; i < 6; ++i) {
        snake.move();
    }
    ASSERT_TRUE(snake.checkCollision());
}

// Тест столкновений с телом
TEST(SnakeGameTest, SnakeSelfCollision) {
    Snake snake(10, 10);
    snake.grow();  // Добавляем элементы, чтобы создать возможность столкновения
    snake.setDirection(UP);
    snake.move();
    snake.setDirection(LEFT);
    snake.move();
    snake.setDirection(DOWN);
    snake.move();
    snake.setDirection(RIGHT);
    snake.move();
    ASSERT_TRUE(snake.checkCollision());
}

// Тест проверки столкновений с едой
TEST(SnakeGameTest, SnakeFoodCollision) {
    Snake snake(10, 10);
    Point food = snake.getBody()[0];  // Устанавливаем еду на голову змеи
    ASSERT_TRUE(snake.checkFoodCollision(food));
}

// Тест генерации еды
TEST(SnakeGameTest, GenerateFood) {
    Snake snake(10, 10);
    Point food = generateRandomFood(10, 10, snake);
    bool isOnSnake = false;

    for (const Point& segment : snake.getBody()) {
        if (segment.x == food.x && segment.y == food.y) {
            isOnSnake = true;
            break;
        }
    }

    ASSERT_FALSE(isOnSnake); // Еда не должна генерироваться на теле змейки
}



} // namespace s21