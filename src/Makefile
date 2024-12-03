# Названия приложений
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

# Директории
SRC_DIR = .
BUILD_DIR = build
BIN_DIR = $(HOME)/bin
OBJ_DIR = obj

# Исходники
SRCS = main.cc brick_game/snake/snake_game.cc gui/desktop/gui_interface.cc brick_game/snake/snake_controller.cc
CONSOLE_SRCS = snake_console/controller/controller.cc snake_console/view/view.cc snake_console/model/creature.cc snake_console/model/food.cc snake_console/model/score.cc snake_console/main_console.cc
TETRIS_SRCS = gui/cli/spare.c brick_game/tetris/tetris_logic.c
MENU_SRCS = main1.cc

# Объектные файлы
OBJS = $(patsubst %.cc, $(BUILD_DIR)/%.o, $(SRCS))
CONSOLE_OBJS = $(patsubst %.cc, $(BUILD_DIR)/%.o, $(CONSOLE_SRCS))
TETRIS_OBJS = $(patsubst %.c, $(BUILD_DIR)/%.o, $(TETRIS_SRCS))
MENU_OBJS = $(patsubst %.cc, $(BUILD_DIR)/%.o, $(MENU_SRCS))

# Цели
.PHONY: all console tetris menu run_console run_tetris run_menu install uninstall clean check_path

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

# Компиляция объектов
$(BUILD_DIR)/%.o: %.cc
	@mkdir -p $$(dirname $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $$(dirname $@)
	$(CC) $(CFLAGS) -c $< -o $@

# Запуск GUI приложения змейки
run: $(BIN_DIR)/$(APP_NAME)
	@echo "Running GUI Snake..."
	@$(BIN_DIR)/$(APP_NAME) &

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
install: all check_path
	@echo "Installing to $(BIN_DIR)..."
	@cp $(BIN_DIR)/$(APP_NAME) $(BIN_DIR)/$(CONSOLE_APP_NAME) $(BIN_DIR)/$(TETRIS_APP_NAME) $(BIN_DIR)/$(MENU_APP_NAME)
	@echo "Installed to $(BIN_DIR)"

check_path:
	@if ! echo $$PATH | grep -q "$(BIN_DIR)"; then \
		echo "Adding $(BIN_DIR) to PATH..."; \
		echo 'export PATH="$(BIN_DIR):$$PATH"' >> ~/.bashrc; \
		echo "Please run 'source ~/.bashrc' or restart your terminal."; \
	fi

# Удаление
uninstall:
	@echo "Uninstalling applications..."
	@rm -f $(BIN_DIR)/$(APP_NAME) $(BIN_DIR)/$(CONSOLE_APP_NAME) $(BIN_DIR)/$(TETRIS_APP_NAME) $(BIN_DIR)/$(MENU_APP_NAME)
	@echo "Applications uninstalled."

# Очистка
clean:
	@echo "Cleaning up..."
	@rm -rf $(BUILD_DIR) $(BIN_DIR)/$(APP_NAME) $(BIN_DIR)/$(CONSOLE_APP_NAME) $(BIN_DIR)/$(TETRIS_APP_NAME) $(BIN_DIR)/$(MENU_APP_NAME)
	@find . -name '*.o' -type f -delete
