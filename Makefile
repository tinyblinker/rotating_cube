CC := gcc
CFLAGS := -O0 -g
LDLIBS := -lm
BIN_DIR := ./bin
SRC_DIR := .

run: build
	$(BIN_DIR)/main

build: clean $(BIN_DIR)
	$(CC) $(CFLAGS) -o $(BIN_DIR)/main $(SRC_DIR)/main.c $(LDLIBS)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

clean:
	rm -rf $(BIN_DIR)
