CC = gcc
CFLAGS = -Wall -Wextra -Werror

SRCS = $(wildcard *.c)
OBJS = $(patsubst %.c, %.o, $(SRCS))

TARGET = shootem

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) `sdl2-config --cflags --libs` -lSDL2 -lSDL2_image -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJS)

