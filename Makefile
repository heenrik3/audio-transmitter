# Nome do executável
TARGET = transmitter

# Diretório dos fontes
SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin

# Lista de arquivos fonte
SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRC))
LIBS = -lasound

# Compilador e flags
CC = gcc
CFLAGS = -Wall -O2

# Regra padrão
all: $(TARGET)

# Criar diretório de objetos se não existir
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR) $(BIN_DIR)

# Compilar o binário
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(BIN_DIR)/$(TARGET) $(OBJ) $(LIBS)

# Compilar cada objeto
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR) format
	$(CC) $(CFLAGS) -c $< -o $@

format:
	uncrustify -c uncrustify.cfg --replace --no-backup $(SRC_DIR)/*.c

# Limpar build
clean:
	rm -rf $(wildcard $(OBJ_DIR)/*.o) $(BIN_DIR)/$(TARGET)

run: $(TARGET)
	clear
	./$(BIN_DIR)/$(TARGET)