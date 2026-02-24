CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -MMD -MP

SRCS = Spaceinvaders.c Spaceinvaders_main.c logger.c save.c scores.c
OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

TARGET = spaceinvaders

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

-include $(DEPS)

clean:
	rm -f *.o *.d $(TARGET).exe $(TARGET)

.PHONY: all clean