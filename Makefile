# ──────────────────────────────────────────────
#  Mini Linux Shell — Makefile
# ──────────────────────────────────────────────

CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
TARGET  = mini-shell
SRCS    = shell.c parser.c builtins.c executor.c
OBJS    = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
