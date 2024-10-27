# Название приложения
APP_NAME = myapp

# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++17 -Wall -pthread `pkg-config --cflags gtk+-3.0`

# Директории с исходниками
SRC_DIR = .
BUILD_DIR = build
BIN_DIR = $(HOME)/bin

# Исходники
SRCS = main.cc brick_game/snake/snake_game.cc gui/desktop/gui_interface.cc
OBJS = $(patsubst %.cc, $(BUILD_DIR)/%.o, $(SRCS))

# Цели
.PHONY: all install uninstall clean check_path

all: $(BIN_DIR)/$(APP_NAME) run

# Сборка приложения
$(BIN_DIR)/$(APP_NAME): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(OBJS) -o $@ `pkg-config --libs gtk+-3.0`

# Компиляция объектов
$(BUILD_DIR)/%.o: %.cc
	@mkdir -p $$(dirname $@) # Создаем директорию для выходного файла
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Запуск приложения
run: $(BIN_DIR)/$(APP_NAME)
	@echo "Running $(APP_NAME)..."
	@$(BIN_DIR)/$(APP_NAME) & # Запускаем приложение в фоновом режиме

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
	@echo "Uninstalling $(APP_NAME)..."
	@rm -f $(BIN_DIR)/$(APP_NAME)
	@echo "Uninstalled $(APP_NAME)"

# Очистка
clean:
	@echo "Cleaning up..."
	@rm -rf $(BUILD_DIR) $(BIN_DIR)/$(APP_NAME)
	@find . -name '*.o' -type f -delete
