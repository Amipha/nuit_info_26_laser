BIN     = lab
BIN_DIR = bin
OBJ_DIR = obj
SRC_DIR = src
INC_DIR = include
RAY_INC = raylib/include

RAYFLAGS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
CFLAGS   = -I $(INC_DIR) -I $(RAY_INC) -Wall -g -MMD -MP

SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEP = $(OBJ:.o=.d)

all: $(BIN_DIR)/$(BIN)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/$(BIN): $(OBJ)
	@mkdir -p $(BIN_DIR)
	$(CC) -o $@ $^ $(RAYFLAGS)

run: all
	./$(BIN_DIR)/$(BIN)

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

.PHONY: all run clean

-include $(DEP)
