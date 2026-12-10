CC      ?= gcc
CFLAGS  ?= -Wall -Wextra -std=c11 -O2
SRC     := $(wildcard src/*.c)
OBJ     := $(SRC:src/%.c=build/%.o)
BIN     := bin/tc

all: $(BIN)

$(BIN): $(OBJ)
	@mkdir -p bin
	$(CC) $(OBJ) -o $@

build/%.o: src/%.c $(wildcard src/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) -DINCLUDE_DIR='"$(CURDIR)/include"' -c $< -o $@

test: $(BIN)
	@sh testler/calistir.sh

clean:
	rm -rf build bin testler/*.c $(basename $(wildcard testler/*.tc))

.PHONY: all test clean
