# Компилятор и флаги
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Iinclude
LDFLAGS = -lssl -lcrypto -lcurl

# Директории
SRC_DIR = src
INC_DIR = include
BIN_DIR = bin
OBJ_DIR = obj

# Исходные файлы
SOURCES = $(SRC_DIR)/main.cpp $(SRC_DIR)/hash.cpp $(SRC_DIR)/api_client.cpp
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
TARGET = $(BIN_DIR)/seed_hasher

# Основная цель - сборка проекта
all: $(TARGET)

# Сборка основного бинарника
$(TARGET): $(OBJECTS) | $(BIN_DIR)
	$(CXX) $(OBJECTS) -o $@ $(LDFLAGS)

# Компиляция объектных файлов
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Создание выходных директорий
$(BIN_DIR):
	mkdir -p $(BIN_DIR)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Запуск бинарника
run: $(TARGET)
	./$(TARGET)

# Очистка проекта
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

# Пересборка
rebuild: clean all

# Проверка зависимостей (необязательно, но полезно)
check-deps:
	@echo "Checking dependencies..."
	@if ! pkg-config --exists libcurl; then \
		echo "Error: libcurl not found. Install: sudo apt-get install libcurl4-openssl-dev"; \
		exit 1; \
	fi
	@if ! pkg-config --exists openssl; then \
		echo "Error: OpenSSL not found. Install: sudo apt-get install libssl-dev"; \
		exit 1; \
	fi
	@echo "All dependencies found ✓"

# Помощь
help:
	@echo "Available targets:"
	@echo "  all       - Build the project (default)"
	@echo "  run       - Build and run the binary"
	@echo "  clean     - Clean build artifacts"
	@echo "  rebuild   - Clean and rebuild"
	@echo "  check-deps - Check for required dependencies"

.PHONY: all run clean rebuild check-deps help