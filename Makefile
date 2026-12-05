CC = gcc

CPPFLAGS = -Iinclude
CFLAGS = -Wall -Wextra -Wpedantic -std=c17

TARGET = build/anf

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c,build/%.o,$(SRC))
DEP = $(OBJ:.o=.d)

TEST_SRC = $(wildcard tests/*.c)
APP_SRC = $(filter-out src/main.c,$(SRC))
TEST_TARGET = build/test_runner

HEADERS = $(wildcard include/*.h)

all: $(TARGET)

$(TARGET): $(OBJ)
	mkdir -p $(dir $@)
	$(CC) $(LDFLAGS) $(OBJ) $(LDLIBS) -o $@

build/%.o: src/%.c
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(DEP)

debug:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -g -O0" all

release:
	$(MAKE) clean
	$(MAKE) CFLAGS="$(CFLAGS) -O2 -DNDEBUG" all

ifeq ($(strip $(TEST_SRC)),)
test:
	@echo "No test files found."
else
test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(TEST_SRC) $(APP_SRC) $(HEADERS)
	mkdir -p $(dir $@)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(TEST_SRC) $(APP_SRC) $(LDFLAGS) $(LDLIBS) -o $@
endif

clean:
	rm -rf build

.PHONY: all debug release test clean
