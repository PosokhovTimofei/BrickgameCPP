#ifndef TETRIS__LOGIC_H
#define TETRIS_LOGIC_H

#define BOARD_WIDTH 16
#define BOARD_HEIGHT 40
#define GAME_OVER_MESSAGE "Game Over"
#define KEY_P 112          // ASCII code for 'p'
#define KEY_S 115          // ASCII code for 's'
#define KEY_E 101          // ASCII code for 'e'
#define INITIAL_SPEED 205  // Initial speed in microseconds (1 second)
#define SPEED_INCREMENT 20
#define MIN_SPEED 5

#include <ncurses.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <cmocka.h>

typedef struct {
  int x, y;
} Point;

typedef struct {
  Point blocks[4];
  int x, y;           // Позиция тетромино на доске
  int width, height;  // Размеры тетромино
  int color;
} Tetromino;

typedef struct {
  int board[BOARD_HEIGHT][BOARD_WIDTH];
  Tetromino current_tetromino;
  Tetromino next_tetromino;
  int current_score;
  int high_score;
  int speed_level;
} TetrisGame;

void load_high_score(TetrisGame *game);
void save_high_score(TetrisGame *game);
int calculate_timeout(int speed_level);

void display_game_over(int row, int col);

// Функции для работы с игрой
void move_tetromino_down(TetrisGame *game);
int check_collision(TetrisGame *game);
void place_tetromino(TetrisGame *game);
void clear_full_lines(TetrisGame *game);
void rotate_tetromino(TetrisGame *game);
int check_collision_with_tetromino(TetrisGame *game, Tetromino *t);
void spawn_tetromino(TetrisGame *game);
void pause_game(int *paused);
void end_game();
void start_game(TetrisGame *game);
bool is_game_over(TetrisGame *game);

// Функции для генерации случайных тетромино
void init_random();
Tetromino generate_random_tetromino();

#endif
