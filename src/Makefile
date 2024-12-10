APP_NAME = myapp
CONSOLE_APP_NAME = console_snake
TETRIS_APP_NAME = tetris_game
MENU_APP_NAME = game_menu

# Компиляторы и флаги
CXX = g++
CC = gcc
CXXFLAGS = -std=c++17 -Wall -pthread `pkg-config --cflags gtk+-3.0`
CFLAGS = -Wall -Wextra -fprofile-arcs -ftest-coverage -I.
LDFLAGS_CONSOLE = -lncurses
LDFLAGS_GUI = `pkg-config --libs gtk+-3.0`
TETRIS_LDFLAGS = -lncurses -lcmocka
TEST_CXXFLAGS = -I/opt/homebrew/Cellar/googletest/1.15.2/include -fprofile-arcs -ftest-coverage
TEST_LDFLAGS = -L/opt/homebrew/Cellar/googletest/1.15.2/lib -lgtest -lgtest_main -pthread
# Директории
SRC_DIR = .
BUILD_DIR = build
BIN_DIR = $(HOME)/bin
OBJ_DIR = obj
TEST_DIR = tests

# Исходники
SRCS = main.cc brick_game/snake/snake_game.cc gui/desktop/gui_interface.cc brick_game/snake/snake_controller.cc
CONSOLE_SRCS = snake_console/controller/controller.cc snake_console/view/view.cc snake_console/model/creature.cc snake_console/model/food.cc snake_console/model/score.cc snake_console/main_console.cc
TETRIS_SRCS = gui/cli/spare.c brick_game/tetris/tetris_logic.c
MENU_SRCS = main1.cc
TEST_SRCS = $(TEST_DIR)/tests.cpp brick_game/snake/snake_game.cc 

# Объектные файлы
OBJS = $(patsubst %.cc, $(BUILD_DIR)/%.o, $(SRCS))
CONSOLE_OBJS = $(patsubst %.cc, $(BUILD_DIR)/%.o, $(CONSOLE_SRCS))
TETRIS_OBJS = $(patsubst %.c, $(BUILD_DIR)/%.o, $(TETRIS_SRCS))
MENU_OBJS = $(patsubst %.cc, $(BUILD_DIR)/%.o, $(MENU_SRCS))
TEST_OBJS = $(patsubst %.cpp, $(BUILD_DIR)/%.o, $(TEST_SRCS))

TETRIS_TEST_SRCS = $(TEST_DIR)/test_tetris.c
TETRIS_TEST_OBJS = $(patsubst %.c, $(BUILD_DIR)/%.o, $(TETRIS_TEST_SRCS))
TETRIS_OBJS = $(patsubst %.c, $(BUILD_DIR)/%.o, $(TETRIS_SRCS))


SNAKE_TEST_SRCS = $(TEST_DIR)/test_snake.cc

SNAKE_SRCS = snake_console/controller/controller.cc \
              snake_console/view/view.cc \
              snake_console/model/creature.cc \
              snake_console/model/food.cc \
              snake_console/model/score.cc 

# Объектные файлы тестов
SNAKE_TEST_OBJS = $(patsubst %.cc, $(BUILD_DIR)/%.o, $(SNAKE_TEST_SRCS))

# Объектные файлы самой змейки
SNAKE_OBJS = $(patsubst %.cc, $(BUILD_DIR)/%.o, $(SNAKE_SRCS))

# Цели
.PHONY: all console tetris menu run_console run_tetris run_menu install uninstall clean tests

# Сборка всех целей
all: $(BIN_DIR)/$(APP_NAME) $(BIN_DIR)/$(CONSOLE_APP_NAME) $(BIN_DIR)/$(TETRIS_APP_NAME) $(BIN_DIR)/$(MENU_APP_NAME)

# Сборка GUI приложения змейки
$(BIN_DIR)/$(APP_NAME): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS_GUI)

# Сборка консольной змейки
$(BIN_DIR)/$(CONSOLE_APP_NAME): $(CONSOLE_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CONSOLE_OBJS) -o $@ $(LDFLAGS_CONSOLE)

# Сборка игры "Тетрис"
$(BIN_DIR)/$(TETRIS_APP_NAME): $(TETRIS_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $(TETRIS_OBJS) $(TETRIS_LDFLAGS)

# Сборка меню игр
$(BIN_DIR)/$(MENU_APP_NAME): $(MENU_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(MENU_OBJS) -o $@ $(LDFLAGS_CONSOLE)

# Общая цель для компиляции .cc файлов
$(BUILD_DIR)/%.o: %.cc
	@mkdir -p $(dir $@)
	@if echo "$<" | grep -q "tests/\|snake_console"; then \
		echo "Compiling $< with coverage flags"; \
  		$(CXX) $(CXXFLAGS) -fprofile-arcs -ftest-coverage -c $< -o $@; \
	else \
		echo "Compiling $< without coverage flags"; \
  		$(CXX) $(CXXFLAGS) -c $< -o $@; \
	fi

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Запуск GUI приложения змейки
run: $(BIN_DIR)/$(APP_NAME)
	@echo "Running GUI Snake..."
	@$(BIN_DIR)/$(APP_NAME) 

# Запуск консольной змейки
run_console: $(BIN_DIR)/$(CONSOLE_APP_NAME)
	@echo "Running Console Snake..."
	@$(BIN_DIR)/$(CONSOLE_APP_NAME)

# Запуск игры "Тетрис"
run_tetris: $(BIN_DIR)/$(TETRIS_APP_NAME)
	@echo "Running Tetris..."
	@$(BIN_DIR)/$(TETRIS_APP_NAME)

# Запуск меню игр
run_menu: $(BIN_DIR)/$(MENU_APP_NAME) $(BIN_DIR)/$(CONSOLE_APP_NAME) $(BIN_DIR)/$(TETRIS_APP_NAME)
	@echo "Running Game Menu..."
	@$(BIN_DIR)/$(MENU_APP_NAME)

# Установка
install: all
	@echo "Installing to $(BIN_DIR)..."
	@cp $(BIN_DIR)/$(APP_NAME) $(BIN_DIR)/$(CONSOLE_APP_NAME) $(BIN_DIR)/$(TETRIS_APP_NAME) $(BIN_DIR)/$(MENU_APP_NAME)
	@echo "Installed to $(BIN_DIR)"

# Удаление
uninstall:
	@echo "Uninstalling applications..."
	@rm -f $(BIN_DIR)/$(APP_NAME) $(BIN_DIR)/$(CONSOLE_APP_NAME) $(BIN_DIR)/$(TETRIS_APP_NAME) $(BIN_DIR)/$(MENU_APP_NAME)
	@echo "Applications uninstalled."

# Очистка
clean:
	@echo "Cleaning up..."
	@rm -rf $(BUILD_DIR)
	@find . -name '*.o' -type f -delete
	@find . -name '*.info' -type f -delete
	@find . -name '*.html' -type f -delete
	@find . -name '*.png' -type f -delete
	@rm -rf coverage_report
	@rm -rf tetris_coverage_report
	
	
test: $(TEST_OBJS)
	@mkdir -p $(BUILD_DIR)/tests
	@echo "Building tests..."
	$(CXX) $(TEST_OBJS) -o $(BUILD_DIR)/tests/tests $(TEST_LDFLAGS) -fprofile-arcs -ftest-coverage
	@echo "Running tests..."
	@$(BUILD_DIR)/tests/tests
	@echo "Generating coverage report..."
	@lcov --capture --directory $(BUILD_DIR) --output-file coverage.info
	@lcov --remove coverage.info '/usr/include/gtest/*' '/usr/include/c++/*' --output-file filtered_coverage.info
	@genhtml filtered_coverage.info --output-directory coverage_report
	@echo "Coverage report generated in ./coverage_report/index.html"

test_tetris: $(TETRIS_TEST_OBJS) $(TETRIS_OBJS)
	@mkdir -p $(BUILD_DIR)/tests
	@echo "Building Tetris tests..."
	$(CXX) $(TETRIS_TEST_OBJS) $(TETRIS_OBJS) -o $(BUILD_DIR)/tests/test_tetris $(TEST_LDFLAGS) -lncurses -lcmocka -fprofile-arcs -ftest-coverage
	@echo "Running Tetris tests..."
	@$(BUILD_DIR)/tests/test_tetris 
	@echo "Generating Tetris coverage report..."
	@lcov --capture --directory $(BUILD_DIR) --output-file tetris_coverage.info
	@lcov --remove tetris_coverage.info '/usr/include/gtest/*' '/usr/include/c++/*' --output-file filtered_tetris_coverage.info
	@genhtml filtered_tetris_coverage.info --output-directory tetris_coverage_report
	@echo "Tetris coverage report generated in ./tetris_coverage_report/index.html"


test_snake: $(SNAKE_TEST_OBJS) $(SNAKE_OBJS)
	@mkdir -p $(BUILD_DIR)/tests
	@echo "Building Snake tests..."
	$(CXX) $(SNAKE_TEST_OBJS) $(SNAKE_OBJS) -o $(BUILD_DIR)/tests/test_snake $(TEST_LDFLAGS) -lncurses -lgtest -lgtest_main -pthread -fprofile-arcs -ftest-coverage
	@echo "Running Snake tests..."
	@$(BUILD_DIR)/tests/test_snake
	@echo "Generating Snake coverage report..."
	lcov --capture --directory $(BUILD_DIR) --output-file snake_coverage.info
	@echo "Filtering coverage report..."
	lcov --remove snake_coverage.info '/usr/include/*' '/Library/Developer/*' '/opt/homebrew/Cellar/*' '*/gtest/*' --output-file filtered_snake_coverage.info
	@echo "Generating HTML coverage report..."
	genhtml --output-directory coverage_report filtered_snake_coverage.info
	@echo "Snake coverage report generated in ./coverage_report/index.html"