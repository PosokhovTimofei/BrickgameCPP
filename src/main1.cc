#include <iostream>
#include <cstdlib> 
#include <string>

void runSnakeGame() {
    std::cout << "Запуск игры Змейка..." << std::endl;
    system("/home/boycebre/bin/console_snake"); 
}

void runTetrisGame() {
    std::cout << "Запуск игры Тетрис..." << std::endl;
    system("/home/boycebre/bin/tetris_game");  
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
            runTetrisGame(); 
        } else if (choice == 2) {
            runSnakeGame();  
        } else if (choice == 3) {
            std::cout << "Выход из игры...\n";
            break;  
        } else {
            std::cout << "Неверный выбор! Попробуйте снова.\n";
        }
    }

    return 0;
}
