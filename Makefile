# Nome do executável
TARGET = nano2

# Compilador e flags
CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99 -g
LDFLAGS =

# Diretórios
SRC_DIR = .
OBJ_DIR = obj

# Arquivos fonte e objetos
SRCS = $(wildcard $(SRC_DIR)/*.c)
OBJS = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))

# Regra padrão
all: $(TARGET)

# Linkagem final
$(TARGET): $(OBJS)
	@echo "Linkando $(TARGET)..."
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compilação individual de .c para .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "Compilando $<..."
	$(CC) $(CFLAGS) -c $< -o $@

# Executar o programa
run: $(TARGET)
	./$(TARGET)

# Valgrind (debug de memória)
valgrind: $(TARGET)
	valgrind --leak-check=full --track-origins=yes ./$(TARGET)

# Limpeza dos objetos e binários
clean:
	@echo "Limpando arquivos temporários..."
	rm -rf $(OBJ_DIR) $(TARGET)

# Força a recompilação de tudo
rebuild: clean all

.PHONY: all clean run valgrind rebuild
