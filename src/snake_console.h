#ifndef NEW_GAME_H
#define NEW_GAME_H

#include <ncurses.h>
#include <thread>
#include <chrono>
#include <vector>
#include <string>

namespace s21 {

extern bool is_boost_enabled;
extern int base_speed;
extern int boost_speed;
extern int active_speed;
extern bool is_playing;

struct Coordinate {
    int x, y;
};

enum MovementDirection { UPWARD, DOWNWARD, LEFTWARD, RIGHTWARD };

class Creature {
public:
    Creature(int arenaWidth, int arenaHeight);
    void advance();
    void updateDirection(MovementDirection newDirection);
    void extendBody();
    bool detectCollision() const;
    bool detectFoodConsumption(const Coordinate& foodPosition) const;

    const std::vector<Coordinate>& getSegments() const;
    int getSize() const;
    int getArenaWidth() const;
    int getArenaHeight() const;

private:
    std::vector<Coordinate> segments;
    int arenaWidth, arenaHeight;
    MovementDirection movementDirection;
};

// Работа с рекордами
int loadTopScore(const std::string& filePath);
void saveTopScore(const std::string& filePath, int score);

// Генерация еды
Coordinate generateFood(int arenaWidth, int arenaHeight, const Creature& creature);

// Отрисовка
void renderGame(const Creature& creature, const Coordinate& foodPosition, int topScore);

// Основной игровой процесс
void mainGameCycle();



}  // namespace game_engine

#endif  // NEW_GAME_H