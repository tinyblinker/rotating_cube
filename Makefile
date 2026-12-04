CC := gcc
CFLAGS := -O0
LDLIBS := -lm
BIN_DIR := bin
SRC_DIR := .

build: $(BIN_DIR)
	$(CC) $(CFLAGS) -o $(BIN_DIR)/main $(SRC_DIR)/main.c $(LDLIBS)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

clean:
	rm -rf $(BIN_DIR)
