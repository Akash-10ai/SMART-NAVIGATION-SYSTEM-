CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
SRC = main.c src/graph.c src/stack.c src/queue.c src/dijkstra.c src/sort.c src/search.c src/fileio.c src/utils.c
OBJ = $(SRC:.c=.o)
TARGET = navigation_system

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all clean
