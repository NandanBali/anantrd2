SRC = $(wildcard src/*.c)
OBJS = $(patsubst src/%.c, build/%.o, $(SRC))
FLAGS = -Wall -Werror
TARGET = task1

CC = gcc

all: $(TARGET)

$(TARGET): $(OBJS)
	echo "compiling object files"
	echo $^
	$(CC) $(FLAGS) -o $@ $^

build/%.o: src/%.c | build/
	$(CC) $(FLAGS) -c $< -o $@

build/:
	mkdir -p build

.PHONY: clean
clean:
	rm -rf build/ $(TARGET)
