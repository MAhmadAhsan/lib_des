CC      := gcc
CFLAGS  := -Wall -Wextra -Werror -Iinclude
LDFLAGS := -L. -ldes

SRCS    := $(wildcard src/*.c)
OBJS    := $(SRCS:.c=.o)
LIB     := libdes.a
TEST_BIN := unit_test

.PHONY: all clean test

all: $(LIB)

$(LIB): $(OBJS)
	ar rcs $@ $^

# Explicitly handle the src/ directory pattern
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB)
	$(CC) $(CFLAGS) tests/unit_test.c -o $(TEST_BIN) $(LDFLAGS)
	./$(TEST_BIN)

clean:
	rm -f $(OBJS) $(LIB) $(TEST_BIN)