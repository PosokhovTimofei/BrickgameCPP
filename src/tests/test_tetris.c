#include "../brick_game/tetris/tetris_logic.h"

// Тестирование функции check_collision при отсутствии коллизий
static void test_check_collision_no_collision(void **state) {
  (void)state;  // Unused

  TetrisGame game;
  memset(&game, 0, sizeof(TetrisGame));
  game.current_tetromino.x =
      5;  // Устанавливаем координаты так, чтобы не было коллизий
  game.current_tetromino.y = 0;
  game.current_tetromino.blocks[0] = (Point){0, 1};
  game.current_tetromino.blocks[1] = (Point){1, 1};
  game.current_tetromino.blocks[2] = (Point){2, 1};
  game.current_tetromino.blocks[3] = (Point){3, 1};

  int result = check_collision(&game);

  assert_int_equal(result, 0);  // Ожидаем, что не будет коллизий
}

// Тестирование функции check_collision при наличии коллизий
static void test_check_collision_with_collision(void **state) {
  (void)state;  // Unused

  TetrisGame game;
  memset(&game, 0, sizeof(TetrisGame));
  game.current_tetromino.x =
      5;  // Устанавливаем координаты так, чтобы были коллизии
  game.current_tetromino.y = 0;
  game.current_tetromino.blocks[0] = (Point){0, 1};
  game.current_tetromino.blocks[1] = (Point){1, 1};
  game.current_tetromino.blocks[2] = (Point){2, 1};
  game.current_tetromino.blocks[3] = (Point){3, 1};

  // Делаем одну из клеток поля занятой
  game.board[1][6] = 1;

  int result = check_collision(&game);

  assert_int_equal(result, 1);  // Ожидаем, что будет обнаружена коллизия
}

// Тестирование функции clear_full_lines при отсутствии полных линий
static void test_clear_full_lines_no_lines(void **state) {
  (void)state;  // Unused

  TetrisGame game;
  memset(&game, 0, sizeof(TetrisGame));

  // Устанавливаем пустое поле
  for (int y = 0; y < BOARD_HEIGHT; y++) {
    for (int x = 0; x < BOARD_WIDTH; x++) {
      game.board[y][x] = 0;
    }
  }

  clear_full_lines(&game);

  assert_int_equal(game.current_score, 0);  // Ожидаем, что счет не изменится
}

// Тестирование функции clear_full_lines при наличии полной линии
static void test_clear_full_lines_with_lines(void **state) {
  (void)state;  // Unused

  TetrisGame game;
  memset(&game, 0, sizeof(TetrisGame));

  // Создаем полную линию внизу поля
  for (int x = 0; x < BOARD_WIDTH; x++) {
    game.board[BOARD_HEIGHT - 1][x] = 1;
  }

  clear_full_lines(&game);

  assert_int_equal(game.current_score,
                   100);  // Ожидаем, что счет увеличится на 100
}

// Тестирование функции is_game_over при отсутствии блоков в начальной позиции
static void test_is_game_over_no_blocks(void **state) {
  (void)state;  // Unused

  TetrisGame game;
  memset(&game, 0, sizeof(TetrisGame));

  // Устанавливаем пустое поле
  for (int y = 0; y < BOARD_HEIGHT; y++) {
    for (int x = 0; x < BOARD_WIDTH; x++) {
      game.board[y][x] = 0;
    }
  }

  bool result = is_game_over(&game);

  assert_false(result);  // Ожидаем, что игра не окончена
}

// Тестирование функции is_game_over при наличии блоков в начальной позиции
static void test_is_game_over_with_blocks(void **state) {
  (void)state;  // Unused

  TetrisGame game;
  memset(&game, 0, sizeof(TetrisGame));

  // Создаем блоки в начальной позиции (верхняя строка поля)
  for (int x = 0; x < BOARD_WIDTH; x++) {
    game.board[0][x] = 1;
  }

  bool result = is_game_over(&game);

  assert_true(result);  // Ожидаем, что игра окончена
}

static void test_start_game(void **state) {
  (void)state;  // Unused

  TetrisGame game;
  memset(&game, 0, sizeof(TetrisGame));

  start_game(&game);

  assert_int_equal(game.current_score, 0);  // Убедимся, что счет сброшен
  assert_int_equal(game.speed_level,
                   1);  // Убедимся, что уровень установлен на 1
}

// Тестирование функции pause_game
static void test_pause_game(void **state) {
  (void)state;  // Unused

  int paused = 0;
  pause_game(&paused);

  // Проверяем, что после вызова pause_game значение paused инвертировано
  assert_int_equal(paused, 1);  // Убедимся, что игра находится в режиме паузы

  // Снова вызываем pause_game, чтобы вернуться в обычный режим игры
  pause_game(&paused);
  assert_int_equal(paused,
                   0);  // Убедимся, что игра не находится в режиме паузы
}

int t_main(void) {
  const struct CMUnitTest tests[] = {
      cmocka_unit_test(test_check_collision_no_collision),
      cmocka_unit_test(test_check_collision_with_collision),
      cmocka_unit_test(test_clear_full_lines_no_lines),
      cmocka_unit_test(test_clear_full_lines_with_lines),
      cmocka_unit_test(test_is_game_over_no_blocks),
      cmocka_unit_test(test_is_game_over_with_blocks),
      cmocka_unit_test(test_start_game),
      cmocka_unit_test(test_pause_game),
  };

  return cmocka_run_group_tests(tests, NULL, NULL);
}

