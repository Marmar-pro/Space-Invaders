CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -MMD -MP

# Game source files (ONLY the real game main)
GAME_SRCS = Spaceinvaders.c Spaceinvaders_main.c logger.c save.c scores.c
GAME_OBJS = $(GAME_SRCS:.c=.o)

# Test source files (test main instead)
TEST_SRCS = tests.c Spaceinvaders.c logger.c save.c scores.c
TEST_OBJS = $(TEST_SRCS:.c=.o)

GAME = spaceinvaders
TEST = tests

all: $(GAME)

$(GAME): $(GAME_OBJS)
	$(CC) $(CFLAGS) -o $@ $^

tests: $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $(TEST) $^

clean:
	rm -f *.o *.d $(GAME).exe $(TEST).exe $(GAME) $(TEST)

.PHONY: all tests clean