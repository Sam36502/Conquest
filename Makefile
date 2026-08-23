#	
#	Raylib Game Makefile
#	

NAME=conquest
VERSION=0.1.0

SRC_DIR=src
OBJ_DIR=obj

SRC=$(wildcard $(SRC_DIR)/*.c)
OBJ := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))
BIN=$(NAME)

CC=gcc
CPPFLAGS=-Iinclude
CFLAGS=-g -Wall -DVERSION=\"$(VERSION)\"
LDFLAGS=
LDLIBS=-lraylib -lm


.PHONY: run clean release_win

release_win: CPPFLAGS=-Iinclude
release_win: CFLAGS=-O2 -Wall -DVERSION=\"$(VERSION)\" -DRELEASE
release_win: LDFLAGS=-mwindows
release_win: LDLIBS=-lraylib -lgdi32 -lwinmm

release_win: $(BIN)

run: $(BIN)
	./$(BIN)

$(BIN): $(OBJ)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o ./$@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $@

clean:
	$(RM) -rv $(OBJ_DIR) $(BIN)
