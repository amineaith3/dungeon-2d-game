CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -std=c99

SRCS = src/main.c src/map.c src/player.c src/combat.c src/engine.c
OBJS = $(SRCS:.c=.o)
BIN = dungeon_engine

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) $(BIN) $(BIN).exe

.PHONY: all clean
