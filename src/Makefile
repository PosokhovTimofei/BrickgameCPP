# Название приложения
APP_NAME = myapp
CONSOLE_APP_NAME = console_snake

# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Wall -pthread `pkg-config --cflags gtk+-3.0`
LDFLAGS_CONSOLE = -lncurses
LDFLAGS_GUI = `pkg-config --libs gtk+-3.0`

# Директории с исходниками
SRC_DIR = .
BUILD_DIR = build
BIN_DIR = $(HOME)/bin

# Исходники
SRCS = main.cc brick_game/snake/snake_game.cc gui/desktop/gui_interface.cc
CONSOLE_SRCS = snake_console.cc brick_game/snake/snake_game.cc
OBJS = $(patsubst %.cc, $(BUILD_DIR)/%.o, $(SRCS))
CONSOLE_OBJS = $(patsubst %.cc, $(BUILD_DIR)/%.o, $(CONSOLE_SRCS))

# Цели
.PHONY: all console run_console install uninstall clean check_path

all: $(BIN_DIR)/$(APP_NAME) run

# Цель для консольной версии змейки
console: $(BIN_DIR)/$(CONSOLE_APP_NAME) run_console

# Сборка консольного приложения
$(BIN_DIR)/$(CONSOLE_APP_NAME): $(CONSOLE_OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CONSOLE_OBJS) -o $@ $(LDFLAGS_CONSOLE)

# Сборка GUI приложения
$(BIN_DIR)/$(APP_NAME): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS_GUI)

# Компиляция объектов
$(BUILD_DIR)/%.o: %.cc
	@mkdir -p $$(dirname $@) # Создаем директорию для выходного файла
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Запуск GUI приложения
run: $(BIN_DIR)/$(APP_NAME)
	@echo "Running $(APP_NAME)..."
	@$(BIN_DIR)/$(APP_NAME) & # Запускаем приложение в фоновом режиме

# Запуск консольной игры после сборки
run_console: $(BIN_DIR)/$(CONSOLE_APP_NAME)
	@echo "Running $(CONSOLE_APP_NAME)..."
	@$(BIN_DIR)/$(CONSOLE_APP_NAME) # Запускаем консольную версию игры

# Установка
install: all check_path
	@echo "Installing to $(BIN_DIR)..."
	@if [ ! -f $(BIN_DIR)/$(APP_NAME) ]; then \
		cp $(BIN_DIR)/$(APP_NAME) $(BIN_DIR); \
	else \
		echo "Application already installed, skipping copy."; \
	fi
	@echo "Installed to $(BIN_DIR)"

check_path:
	@if ! echo $$PATH | grep -q "$(BIN_DIR)"; then \
		echo "Adding $(BIN_DIR) to PATH..."; \
		echo 'export PATH="$(BIN_DIR):$$PATH"' >> ~/.bashrc; \
		echo "Please run 'source ~/.bashrc' or restart your terminal."; \
	fi

# Удаление
uninstall:
	@echo "Uninstalling $(APP_NAME) and $(CONSOLE_APP_NAME)..."
	@rm -f $(BIN_DIR)/$(APP_NAME) $(BIN_DIR)/$(CONSOLE_APP_NAME)
	@echo "Uninstalled $(APP_NAME) and $(CONSOLE_APP_NAME)"

# Очистка
clean:
	@echo "Cleaning up..."
	@rm -rf $(BUILD_DIR) $(BIN_DIR)/$(APP_NAME) $(BIN_DIR)/$(CONSOLE_APP_NAME)
	@find . -name '*.o' -type f -delete
