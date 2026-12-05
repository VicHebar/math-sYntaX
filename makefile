CC      = gcc
CFLAGS  = -Wall -Wextra -g -std=c11 -Ilib -MMD -MP
LDFLAGS =
TARGET  = math-sYntX.exe
SRCS    = src/exp.c src/parser.c src/ast.c
OBJS    = $(SRCS:src/%.c=build/%.o)
DEPS    = $(OBJS:.o=.d)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	if not exist build mkdir build

-include $(DEPS)

clean:
	del /Q /F $(subst /,\,$(OBJS)) $(TARGET) 2>nul
	rmdir /S /Q build 2>nul