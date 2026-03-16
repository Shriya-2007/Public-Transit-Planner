CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -Iinclude
LDFLAGS = -lm

SRC = src/main.c \
      src/graph.c \
      src/heap.c  \
      src/geo.c   \
      src/dijkstra.c \
      src/gtfs_parser.c

OBJ = $(SRC:.c=.o)
BIN = transit

.PHONY: all clean run

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(BIN)
	./$(BIN)

clean:
	rm -f $(OBJ) $(BIN)