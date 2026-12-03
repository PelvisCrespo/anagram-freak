CC = gcc
CFLAGS = -Wall -Wextra -std=c17
TARGET = build/app

all: $(TARGET)

$(TARGET): src/main.c
	$(CC) $(CFLAGS) src/main.c -o $(TARGET)

debug: CFLAGS += -g -O0
debug: clean all

clean:
	rm -f $(TARGET)

.PHONY: all debug clean
