#include "../../brick_game/tetris/tetris_logic.h"

void draw_game(TetrisGame *game) {
  clear();

  // Отрисовка следующего тетромино
  for (int i = 0; i < 4; i++) {
    int x = game->next_tetromino.blocks[i].x;
    int y = game->next_tetromino.blocks[i].y;
    attron(COLOR_PAIR(game->next_tetromino.color));
    mvprintw(y, (6 + x + 1) * 2, "[]");
    attroff(COLOR_PAIR(game->next_tetromino.color));
  }

  // Отрисовка текущего тетромино
  for (int i = 0; i < 4; i++) {
    int x = game->current_tetromino.blocks[i].x + game->current_tetromino.x;
    int y = game->current_tetromino.blocks[i].y + game->current_tetromino.y;
    attron(COLOR_PAIR(game->current_tetromino.color));
    mvprintw(y + 3, x * 2, "[]");
    attroff(COLOR_PAIR(game->current_tetromino.color));
  }

  // Отрисовка игрового поля
  for (int y = 0; y < BOARD_HEIGHT; y++) {
    for (int x = 0; x < BOARD_WIDTH; x++) {
      if (game->board[y][x]) {
        attron(COLOR_PAIR(game->board[y][x]));
        mvprintw(y + 6, x * 2, "[]");
        attroff(COLOR_PAIR(game->board[y][x]));
      }
    }
  }

  // Отрисовка белых линий по периметру поля
  attron(COLOR_PAIR(1));  // Предполагая, что пара цвет-1 является белой
  for (int x = 1; x < 33; x++) {
    mvprintw(3, x, "-");  // Верхняя горизонтальная линия
    mvprintw(46, x, "-");  // Нижняя горизонтальная линия
  }
  for (int y = 4; y < BOARD_HEIGHT + 6; y++) {
    mvprintw(y, 1, "|");   // Левая вертикальная линия
    mvprintw(y, 32, "|");  // Правая вертикальная линия
  }
  //отрисовка доп линии
  attroff(COLOR_PAIR(1));
  for (int x = 2; x < 32; x++) {
    mvprintw(10, x, "-");
  }

  // Отрисовка счета и рекорда
  mvprintw(10, 35, "Score: %d", game->current_score);
  mvprintw(11, 35, "High Score: %d", game->high_score);
  mvprintw(12, 35, "Level: %d", game->speed_level);

  refresh();
}

void start_game(TetrisGame *game) {
  memset(game, 0, sizeof(TetrisGame));
  spawn_tetromino(game);
  clear();
  refresh();
}

void pause_game(int *paused) {
  *paused = !*paused;
  if (*paused) {
    mvprintw(LINES / 2, COLS / 2 - 5, "Paused");
    refresh();
  } else {
    clear();
    refresh();
  }
}

void end_game() {
  display_game_over(LINES / 2, COLS / 2);
  sleep(2);
  endwin();
  exit(0);
}

void handle_input(TetrisGame *game, int ch, int *paused) {
  switch (ch) {
    case 'q':
      end_game();
      break;
    case KEY_LEFT:
      game->current_tetromino.x--;
      if (check_collision(game)) {
        game->current_tetromino.x++;
      }
      break;
    case KEY_RIGHT:
      game->current_tetromino.x++;
      if (check_collision(game)) {
        game->current_tetromino.x--;
      }
      break;
    case KEY_DOWN:
      move_tetromino_down(game);
      break;
    case KEY_UP:
      rotate_tetromino(game);
      break;
    case 's':
      start_game(game);
      break;
    case 'p':
      pause_game(paused);
      break;
    case 'e':
      end_game();
      break;
  }
}

int main() {
  // Инициализация игры
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  timeout(INITIAL_SPEED);  // Задержка для обновления игры

  // Инициализация цветов
  if (has_colors()) {
    start_color();
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(1, COLOR_RED, COLOR_WHITE);
    init_pair(2, COLOR_RED, COLOR_MAGENTA);
    init_pair(3, COLOR_RED, COLOR_CYAN);
    init_pair(4, COLOR_RED, COLOR_GREEN);
    init_pair(5, COLOR_RED, COLOR_RED);
    init_pair(6, COLOR_RED, COLOR_BLUE);
    init_pair(7, COLOR_RED, COLOR_BLUE);
    init_pair(8, COLOR_RED, COLOR_YELLOW);
  }

  init_random();  // Инициализация генератора случайных чисел

  TetrisGame game;
  game.speed_level = 1;  // Initial speed level
  int paused = 0;

  memset(&game, 0, sizeof(game));
  spawn_tetromino(&game);

  // Основной игровой цикл
  while (1) {
    load_high_score(&game);
    int ch = getch();
    handle_input(&game, ch, &paused);

    if (!paused) {
      move_tetromino_down(&game);
      clear_full_lines(&game);
      save_high_score(&game);  // Save the high score to the file
      draw_game(&game);
      // Update game speed based on speed_level
      timeout(calculate_timeout(game.speed_level));
    }
  }

  endwin();
  return 0;
}

