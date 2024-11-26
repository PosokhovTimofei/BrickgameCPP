#include <iostream>
#include <cstdlib>  // Для system()
#include <string>

void runSnakeGame() {
    std::cout << "Запуск игры Змейка..." << std::endl;
    system("/home/boycebre/bin/console_snake");  // Абсолютный путь к исполняемому файлу
}

void runTetrisGame() {
    std::cout << "Запуск игры Тетрис..." << std::endl;
    system("/home/boycebre/bin/tetris_game");  // Абсолютный путь к исполняемому файлу
}



void showMenu() {
    std::cout << "Выберите игру:\n";
    std::cout << "1. Тетрис\n";
    std::cout << "2. Змейка\n";
    std::cout << "3. Выход\n";
    std::cout << "Введите номер игры: ";
}

int main() {
    int choice = 0;

    while (true) {
        showMenu();
        std::cin >> choice;

        if (choice == 1) {
            runTetrisGame();  // Запуск игры Тетрис
        } else if (choice == 2) {
            runSnakeGame();   // Запуск игры Змейка
        } else if (choice == 3) {
            std::cout << "Выход из игры...\n";
            break;  // Выход из программы
        } else {
            std::cout << "Неверный выбор! Попробуйте снова.\n";
        }
    }

    return 0;
}
