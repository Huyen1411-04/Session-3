CC = gcc
CFLAGS = -Wall -Wextra -O2

TARGETS = memory_layout

all: $(TARGETS)

memory_layout: memory_layout.c
	$(CC) $(CFLAGS) -o memory_layout memory_layout.c

clean:
	rm -f $(TARGETS)

.PHONY: all clean
