#include "tetris_logic.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

bool is_game_over(TetrisGame *game) {
  // Если есть блоки в начальной позиции, то игра окончена
  for (int x = 0; x < BOARD_WIDTH; x++) {
    if (game->board[0][x] != 0) {
      return true;
    }
  }
  return false;
}

void display_game_over(int row, int col) {
  mvprintw(row, col - strlen(GAME_OVER_MESSAGE) / 2, "%s", GAME_OVER_MESSAGE);
  refresh();
}

void move_tetromino_down(TetrisGame *game) {
  game->current_tetromino.y++;
  if (check_collision(game)) {
    game->current_tetromino.y--;
    place_tetromino(game);
    spawn_tetromino(game);
  }
  if (game->current_tetromino.y <= 0) {
    // Проверяем, есть ли блоки под фигурой
    int blocks_underneath = 0;
    for (int i = 0; i < 4; i++) {
      int x = game->current_tetromino.blocks[i].x + game->current_tetromino.x;
      int y = game->current_tetromino.blocks[i].y + game->current_tetromino.y +
              1;  // Проверяем ячейки под фигурой
      if (y >= 0 && y < BOARD_HEIGHT &&
          game->board[y][x] != 0) {  // Если есть блок под фигурой
        blocks_underneath = 1;
        break;
      }
    }
    if (blocks_underneath) {
      // Если достигла и есть фигура под ней, выводим "Game Over" и завершаем
      // игру
      display_game_over(LINES / 2, COLS / 2);
      sleep(5);  // Задержка перед завершением игры
      endwin();
      exit(0);
    }
  }
}

int check_collision(TetrisGame *game) {
  Tetromino *t = &game->current_tetromino;
  for (int i = 0; i < 4; i++) {
    int x = t->blocks[i].x + t->x;
    int y = t->blocks[i].y + t->y;
    if (x < 1 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT ||
        game->board[y][x]) {
      return 1;
    }
  }
  return 0;
}

void place_tetromino(TetrisGame *game) {
  Tetromino *t = &game->current_tetromino;
  for (int i = 0; i < 4; i++) {
    int x = t->blocks[i].x + t->x;
    int y = t->blocks[i].y + t->y;
    if (y >= 0 && y < BOARD_HEIGHT && x >= 0 && x < BOARD_WIDTH) {
      game->board[y][x] = t->color;
    }
  }
}

void clear_full_lines(TetrisGame *game) {
  int lines_cleared = 0;
  for (int y = 0; y < BOARD_HEIGHT; y++) {
    int full = 1;
    for (int x = 1; x < BOARD_WIDTH; x++) {
      if (!game->board[y][x]) {
        full = 0;
        break;
      }
    }
    if (full) {
      lines_cleared++;
      for (int yy = y; yy > 0; yy--) {
        memcpy(game->board[yy], game->board[yy - 1], sizeof(game->board[0]));
      }
      memset(game->board[0], 0, sizeof(game->board[0]));
    }
  }
  if (lines_cleared > 0) {
    int points = 0;
    switch (lines_cleared) {
      case 1:
        points = 100;
        break;
      case 2:
        points = 300;
        break;
      case 3:
        points = 700;
        break;
      case 4:
        points = 1500;
        break;
    }
    game->current_score += points;
    if (game->current_score > game->high_score) {
      game->high_score = game->current_score;
    }
    // Увеличение уровня скорости после очистки строк
    game->speed_level++;
  }
}

void rotate_tetromino(TetrisGame *game) {
  Tetromino *t = &game->current_tetromino;
  Tetromino rotated = *t;

  for (int i = 0; i < 4; i++) {
    int temp = t->blocks[i].x;
    rotated.blocks[i].x = t->blocks[i].y;
    rotated.blocks[i].y = -temp;
  }

  if (!check_collision_with_tetromino(game, &rotated)) {
    *t = rotated;
  }
}

int check_collision_with_tetromino(TetrisGame *game, Tetromino *t) {
  for (int i = 0; i < 4; i++) {
    int x = t->blocks[i].x + t->x;
    int y = t->blocks[i].y + t->y;
    if (x < 0 || x >= BOARD_WIDTH || y < 0 || y >= BOARD_HEIGHT ||
        game->board[y][x]) {
      return 1;
    }
  }
  return 0;
}

void spawn_tetromino(TetrisGame *game) {
  static int first_spawn =
      1;  // Флаг, чтобы определить, является ли это первым спавном

  if (first_spawn) {
    game->current_tetromino = generate_random_tetromino();
    game->next_tetromino =
        generate_random_tetromino();  // Генерация следующего тетромино
    first_spawn = 0;  // Сбрасываем флаг, чтобы в будущем не генерировать
                      // случайное тетромино снова
  } else {
    game->current_tetromino =
        game->next_tetromino;  // Используем следующее тетромино, которое было
                               // сохранено ранее
    game->next_tetromino =
        generate_random_tetromino();  // Генерация нового следующего тетромино
  }
}

void load_high_score(TetrisGame *game) {
  FILE *file = fopen("highscore.txt", "r");
  if (file) {
    if (fscanf(file, "%d", &game->high_score) != 1) {
      game->high_score = 0;  // Reset if reading fails
    }
    fclose(file);
  } else {
    printf("High score loaded: %d\n", game->high_score);  // Debugging statement
  }
}

void save_high_score(TetrisGame *game) {
  FILE *file = fopen("highscore.txt", "r+");
  if (file) {
    int current_high_score = 0;
    fscanf(file, "%d",
           &current_high_score);  // Read the current high score from the file

    if (game->high_score > current_high_score) {
      fseek(file, 0, SEEK_SET);  // Move the file pointer to the beginning
      fprintf(file, "%d",
              game->high_score);  // Write the new high score to the file
    }

    fclose(file);
    printf("High score saved: %d\n", game->high_score);  // Debugging statement
  } else {
    // Если файл не может быть открыт, просто записываем текущий рекорд в файл
    file = fopen("highscore.txt", "w");
    if (file) {
      fprintf(file, "%d",
              game->high_score);  // Write the new high score to the file
      fclose(file);
      printf("High score saved: %d\n",
             game->high_score);  // Debugging statement
    } else {
      printf("Error: Could not open highscore.txt for writing!\n");
    }
  }
}

int calculate_timeout(int speed_level) {
  int base_timeout = INITIAL_SPEED;  // Initial base timeout
  int reduced_timeout =
      SPEED_INCREMENT * (speed_level - 1);  // Reduced timeout per level
  int timeout = base_timeout - reduced_timeout;

  // Ensure timeout doesn't go below minimum speed
  if (timeout < MIN_SPEED) {
    timeout = MIN_SPEED;
  }

  return timeout;
}

void init_random() { srand(time(NULL)); }

Tetromino generate_random_tetromino() {
  Tetromino t;
  int type = rand() % 7;  // Случайное число от 0 до 6

  switch (type) {
    case 0:  // I-образный
      t.color = 1;
      t.blocks[0] = (Point){0, 1};
      t.blocks[1] = (Point){1, 1};
      t.blocks[2] = (Point){2, 1};
      t.blocks[3] = (Point){3, 1};
      t.width = 4;
      t.height = 1;
      break;
    case 1:  // O-образный
      t.color = 2;
      t.blocks[0] = (Point){0, 1};
      t.blocks[1] = (Point){1, 1};
      t.blocks[2] = (Point){0, 2};
      t.blocks[3] = (Point){1, 2};
      t.width = 2;
      t.height = 2;
      break;
    case 2:  // Z-образный
      t.color = 3;
      t.blocks[0] = (Point){0, 1};
      t.blocks[1] = (Point){1, 1};
      t.blocks[2] = (Point){1, 2};
      t.blocks[3] = (Point){2, 2};
      t.width = 2;
      t.height = 2;
      break;
    case 3:  // Z-образный в другую сторону
      t.color = 4;
      t.blocks[0] = (Point){0, 2};
      t.blocks[1] = (Point){1, 1};
      t.blocks[2] = (Point){1, 2};
      t.blocks[3] = (Point){2, 1};
      t.width = 2;
      t.height = 2;
      break;
    case 4:  // L-образный
      t.color = 5;
      t.blocks[0] = (Point){0, 1};
      t.blocks[1] = (Point){0, 2};
      t.blocks[2] = (Point){1, 2};
      t.blocks[3] = (Point){2, 2};
      t.width = 2;
      t.height = 2;
      break;
    case 5:  // J-образный
      t.color = 7;
      t.blocks[0] = (Point){2, 1};
      t.blocks[1] = (Point){0, 2};
      t.blocks[2] = (Point){1, 2};
      t.blocks[3] = (Point){2, 2};
      t.width = 2;
      t.height = 2;
      break;
    case 6:  // J-образный
      t.color = 8;
      t.blocks[0] = (Point){1, 1};
      t.blocks[1] = (Point){0, 2};
      t.blocks[2] = (Point){1, 2};
      t.blocks[3] = (Point){2, 2};
      t.width = 2;
      t.height = 2;
      break;
  }
  t.x = BOARD_WIDTH / 2 - t.width / 2;
  t.y = 0;
  return t;
}

